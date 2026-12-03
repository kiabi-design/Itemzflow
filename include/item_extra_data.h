#pragma once

/*
 * ItemExtraData - moved to separate header to avoid including <unordered_map>
 * in GLES2_common.h which pulls in <cmath> and causes conflicts with
 * OpenOrbis toolchain's math.h
 */

#include <map>
#include <string>

struct ItemExtraData {
    std::map<std::string, std::string> extra_sfo_data;
};