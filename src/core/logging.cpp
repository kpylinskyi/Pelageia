#include "pel/core/logging.hpp"

#include "pel/core/config.hpp"

#include <spdlog/async.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <cstddef>
#include <memory>

namespace pel
{
    ScopedLogging::ScopedLogging()
    {
        constexpr std::size_t log_queue_size = 8192; // messages; ~a few MB
        constexpr std::size_t log_threads = 1;       // 1 keeps messages in order
        spdlog::init_thread_pool(log_queue_size, log_threads);

        const auto sink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>();
        const auto logger = std::make_shared<spdlog::async_logger>(
            "pelageia", sink, spdlog::thread_pool(), spdlog::async_overflow_policy::overrun_oldest);

        logger->set_level(debug_build ? spdlog::level::debug : spdlog::level::info);
        logger->flush_on(spdlog::level::err);
        spdlog::set_default_logger(logger);
    }

    ScopedLogging::~ScopedLogging()
    {
        spdlog::shutdown();
    }
} // namespace pel
