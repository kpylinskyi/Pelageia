#pragma once

/// @file
/// @brief The setup of the application log.

namespace pel
{
    /// @brief Starts the log and stops it at the end of its scope.
    ///
    /// The constructor sets an asynchronous spdlog logger as the default logger.
    /// The logger writes to stderr. The destructor writes all messages and stops spdlog.
    /// Make one object at the start of main().
    class ScopedLogging
    {
    public:
        /// @brief Starts the log.
        ScopedLogging();

        /// @brief Writes all messages and stops the log.
        ~ScopedLogging();

        /// @name Ownership
        /// The log is global. You cannot copy or move this object.
        /// @{
        ScopedLogging(const ScopedLogging&) = delete;
        ScopedLogging& operator=(const ScopedLogging&) = delete;
        ScopedLogging(ScopedLogging&&) = delete;
        ScopedLogging& operator=(ScopedLogging&&) = delete;
        /// @}
    };
} // namespace pel
