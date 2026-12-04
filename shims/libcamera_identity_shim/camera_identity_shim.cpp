//
// SPDX-FileCopyrightText: Paranoid Android
// SPDX-License-Identifier: Apache-2.0
//

#include <dlfcn.h>
#include <string.h>
#include <sys/system_properties.h>

// The ArcSoft and camera HAL libraries fail when a spoofing module (such as PIF)
// overrides device identity properties. Always return the real vendor values
// across both legacy (__system_property_get) and modern (__system_property_find)
// Bionic property lookup paths.
namespace {

struct PropMap {
    const char* from;
    const char* to;
};

constexpr PropMap kPropMaps[] = {
        {"ro.product.model", "ro.product.vendor.model"},
        {"ro.product.system.model", "ro.product.vendor.model"},
        {"ro.product.manufacturer", "ro.product.vendor.manufacturer"},
        {"ro.product.system.manufacturer", "ro.product.vendor.manufacturer"},
        {"ro.product.brand", "ro.product.vendor.brand"},
        {"ro.product.system.brand", "ro.product.vendor.brand"},
        {"ro.product.device", "ro.product.vendor.device"},
        {"ro.product.system.device", "ro.product.vendor.device"},
        {"ro.build.product", "ro.product.vendor.device"},
        {"ro.product.name", "ro.product.vendor.name"},
        {"ro.product.system.name", "ro.product.vendor.name"},
};

const char* remap_prop_name(const char* name) {
    if (!name) return name;
    for (const auto& entry : kPropMaps) {
        if (!strcmp(name, entry.from)) {
            return entry.to;
        }
    }
    return name;
}

}  // namespace

extern "C" int __system_property_get(const char* name, char* value) {
    static const auto real = reinterpret_cast<int (*)(const char*, char*)>(
            dlsym(RTLD_NEXT, "__system_property_get"));
    return real(remap_prop_name(name), value);
}

extern "C" const prop_info* __system_property_find(const char* name) {
    static const auto real = reinterpret_cast<const prop_info* (*)(const char*)>(
            dlsym(RTLD_NEXT, "__system_property_find"));
    return real(remap_prop_name(name));
}
