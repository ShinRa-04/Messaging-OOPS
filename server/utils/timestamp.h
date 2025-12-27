#pragma once
#include <string>

class Timestamp {
public:
    // returns ISO 8601 UTC string, e.g., 2025-11-09T10:00:00Z
    static std::string nowUTC();
};
