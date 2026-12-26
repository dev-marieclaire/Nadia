// modern/nadia.c
#include <nadia.h>
#include <platform/api.h>

#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* LOGGING */

// Returns a short, fixed-width tag for a log level.
static const char *log_level_tag(nadia_log_level_t level)
{
    switch (level)
    {
        case NADIA_LOG_TRACE: return "TRACE";
        case NADIA_LOG_DEBUG: return "DEBUG";
        case NADIA_LOG_INFO:  return "INFO ";
        case NADIA_LOG_WARN:  return "WARN ";
        case NADIA_LOG_ERROR: return "ERROR";
        case NADIA_LOG_FATAL: return "FATAL";
        default:              return "?????";
    }
}

#ifdef NADIA_LOG_COLOR
// Returns an ANSI escape sequence that colors the given level, or the
// reset sequence if the level is unknown. Only compiled when the user
// defines NADIA_LOG_COLOR before including nadia.h.
static const char *log_level_color(nadia_log_level_t level)
{
    switch (level)
    {
        case NADIA_LOG_TRACE: return "\x1b[90m";    // bright black
        case NADIA_LOG_DEBUG: return "\x1b[36m";    // cyan
        case NADIA_LOG_INFO:  return "\x1b[32m";    // green
        case NADIA_LOG_WARN:  return "\x1b[33m";    // yellow
        case NADIA_LOG_ERROR: return "\x1b[31m";    // red
        case NADIA_LOG_FATAL: return "\x1b[1;35m";  // bold magenta
        default:              return "\x1b[0m";     // reset
    }
}
#endif

// Structured logger. Renders the caller's message into a stack buffer
// first so the trailing newline can be inspected without ever treating
// the message itself as a format string. Messages below the current
// threshold are discarded.
static void modern_logf(nadia_log_level_t level, const char *fmt, ...)
{
    if (!fmt) return;
    if (level < NADIA_CORE.log_level) return;

    char body[1024];

    va_list ap;
    va_start(ap, fmt);
    int written = vsnprintf(body, sizeof(body), fmt, ap);
    va_end(ap);

    if (written < 0) return; // encoding error

    // Truncation marker: overwrite the last few bytes if the message did
    // not fit. The trailing NUL that vsnprintf placed remains intact.
    if ((size_t) written >= sizeof(body))
    {
        body[sizeof(body) - 2] = '.';
        body[sizeof(body) - 3] = '.';
        body[sizeof(body) - 4] = '.';
    }

    // Only append a newline if the message doesn't already end with one,
    // so callers that include "\n" in their format don't double up.
    size_t len = strlen(body);
    int needs_newline = (len == 0) || (body[len - 1] != '\n');

    uint64_t ms = SDL_GetTicks64();

    #ifdef NADIA_LOG_COLOR
        fprintf(stderr, "%s[%010llu] [%s]\x1b[0m %s%s",
            log_level_color(level),
            (unsigned long long) ms,
            log_level_tag(level),
            body,
            needs_newline ? "\n" : "");
    #else
        fprintf(stderr, "[%010llu] [%s] %s%s",
            (unsigned long long) ms,
            log_level_tag(level),
            body,
            needs_newline ? "\n" : "");
    #endif
}

// Backward-compatible shorthand for an INFO-level message.
// Uses "%s" so callers cannot accidentally supply a format string.
static void modern_log(const char *message)
{
    if (!message) return;
    modern_logf(NADIA_LOG_INFO, "%s", message);
}

// Sets the minimum level that will be printed.
static void modern_set_log_level(nadia_log_level_t level)
{
    NADIA_CORE.log_level = level;
}

// Enables or disables debug mode. Debug mode drops the log level to TRACE
// so that every message is emitted.
static void modern_set_debug_mode(uint8_t status)
{
    NADIA_CORE.debug_mode = status;
    NADIA_CORE.log_level  = status ? NADIA_LOG_TRACE : NADIA_LOG_INFO;
}

/* NADIA CORE */

// Initializes the logical environment.
static void init(config_t *configs)
{
    NADIA_LOG_INFO("Nadia is starting...\n");

    if (!configs) // The core can run on library-owned defaults, so this is a warning.
    {
        NADIA_LOG_WARN("!! Nadia warning: configs pointer is null. Using global defaults. !!\n");
    }

    // Initializes the library.
    NADIA_LOG_INFO(">> Nadia: Initializing SDL.\n");
    if (NADIA_BACKEND.init())
    {
        NADIA_LOG_FATAL("! Nadia failed: Couldn't initialize backend !\n");
        NADIA_CORE.state = NADIA_STATE_INIT_FAILURE;
        return;
    }
    NADIA_LOG_INFO(">> Nadia: success.\n");

    // If everything went fine, then the status is set to RUNNING.
    NADIA_CORE.state = NADIA_STATE_RUNNING;
    NADIA_LOG_INFO("Nadia is now running.\n\n");
}

// Destroys the logical environment.
static void quit(void)
{
    NADIA_BACKEND.quit();
    if (NADIA_CORE.title) free(NADIA_CORE.title);
}

// Returns the current state of Nadia.
static int get_state(void)
{ return NADIA_CORE.state; }

/* Module: Hi-Res Timer. */
static uint64_t modern_get_ticks(void) { return SDL_GetTicks64(); }
static void modern_sleep(uint32_t ms)  { SDL_Delay(ms); }

/* Module: Input. */
static int modern_poll_events(void *event)
{ return SDL_PollEvent((SDL_Event *) event); }

/* CONVENIENCE WRAPPERS */

// Delays execution in miliseconds.
void nadia_await(unsigned int ms)
{ NADIA_CORE.sleep_ms(ms); }

// Delays execution in seconds.
void nadia_await_seconds(unsigned int s)
{ NADIA_CORE.sleep_ms(s * 1000); }

/* CORE VTABLE */

nadia_core_t NADIA_CORE = {
    .init           = init,
    .quit           = quit,
    .get_state      = get_state,
    .get_ticks_ms   = modern_get_ticks,
    .sleep_ms       = modern_sleep,
    .log            = modern_log,
    .logf           = modern_logf,
    .set_log_level  = modern_set_log_level,
    .set_debug_mode = modern_set_debug_mode,
    .poll_events    = modern_poll_events,
    .state          = NADIA_STATE_INITIALIZING,
    .debug_mode     = 0x00,
    .log_level      = NADIA_LOG_INFO
};
