#pragma once

namespace pel::gl
{
    // Routes GL debug messages to the logger. Needs a debug context; no-op otherwise.
    void enable_debug_output();
} // namespace pel::gl
