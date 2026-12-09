#pragma once

namespace pel
{
    class ScopedLogging
    {
    public:
        ScopedLogging();
        ~ScopedLogging();

        // delete copy
        ScopedLogging(const ScopedLogging&) = delete;
        ScopedLogging& operator=(const ScopedLogging&) = delete;

        // delete move
        ScopedLogging(ScopedLogging&&) = delete;
        ScopedLogging& operator=(ScopedLogging&&) = delete;
    };
} // namespace pel
