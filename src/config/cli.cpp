#include "config/cli.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace rfxh::config {

// 1. Taruh print_help() di paling atas agar dikenali oleh CLI_RULES di bawahnya
static void print_help() {
    std::printf(
        "Usage: rfxh [options]\n\n"
        "Options:\n"
        "  -l, --logo <name>         Use a logo from fastfetch by name\n"
        "  --rotate-x                Lock rotation to X axis only\n"
        "  --rotate-y                Lock rotation to Y axis only\n"
        "  -s, --speed <float>       Speed multiplier (default 1.0)\n"
        "  --size <float>            Scale the logo (0.5 - 5.0)\n"
        "  --height <n>              Override render height in rows\n"
        "  --no-info                 Just the logo, no system info\n"
        "  --no-color                Disable logo coloring\n"
        "  --frames <n>              Stop after n frames (default 2000)\n"
        "  --infinite                Run forever\n"
        "  --shading-chars <str>     Custom shading ramp (UTF-8)\n"
        "  --fps                     Show FPS counter\n"
        "  --unlimited               No frame cap (render as fast as possible)\n"
        "  -h, --help                Show this help\n\n"
        "Controls (while running):\n"
        "  drag mouse / arrows / WASD  rotate logo\n"
        "  wheel / +/-                 zoom\n"
        "  space                       pause auto-rotation\n"
        "  r                           reset rotation\n"
        "  q / ESC                     quit\n");
}

// 2. Definisi tipe function pointer & struct aturan CLI
using ActionFn = void (*)(CliOptions&, const char*);

struct CliRule {
    const char* long_opt;
    const char* short_opt;
    bool has_value;
    ActionFn action;
};

static constexpr std::array<CliRule, 14> CLI_RULES = {{
    {"--help",          "-h", false, [](CliOptions&, const char*) { print_help(); std::exit(0); }},
    {"--logo",          "-l", true,  [](CliOptions& o, const char* v) { o.logo_name = v; }},
    {"--rotate-x",   nullptr, false, [](CliOptions& o, const char*) { o.rotate_x = true; o.rotate_y = false; }},
    {"--rotate-y",   nullptr, false, [](CliOptions& o, const char*) { o.rotate_x = false; o.rotate_y = true; }},
    {"--speed",         "-s", true,  [](CliOptions& o, const char* v) { o.speed = std::atof(v); }},
    {"--height",     nullptr, true,  [](CliOptions& o, const char* v) { o.config_height = std::atoi(v); }},
    {"--no-info",    nullptr, false, [](CliOptions& o, const char*) { o.show_info = false; }},
    {"--no-color",   nullptr, false, [](CliOptions& o, const char*) { o.use_color = false; }},
    {"--frames",     nullptr, true,  [](CliOptions& o, const char* v) { o.max_frames = std::atoi(v); }},
    {"--infinite",   nullptr, false, [](CliOptions& o, const char*) { o.infinite = true; o.max_frames = 0; }},
    {"--fps",        nullptr, false, [](CliOptions& o, const char*) { o.show_fps = true; }},
    {"--unlimited",  nullptr, false, [](CliOptions& o, const char*) { o.unlimited = true; }},
    {"--shading-chars", nullptr, true, [](CliOptions& o, const char* v) { o.shading_chars = v; }},
    {"--size",       nullptr, true,  [](CliOptions& o, const char* v) {
        o.size_scale = std::atof(v);
        if (o.size_scale < 0.5f) o.size_scale = 0.5f;
        if (o.size_scale > 5.0f) o.size_scale = 5.0f;
    }},
}};

// 3. Fungsi utama menjadi sangat ringkas dan flat
CliOptions parse_cli(int argc, char** argv) {
    CliOptions opts;

    for (int i = 1; i < argc; i++) {
        for (const auto& rule : CLI_RULES) {
            bool match = (std::strcmp(argv[i], rule.long_opt) == 0) ||
                         (rule.short_opt && std::strcmp(argv[i], rule.short_opt) == 0);
            if (!match) continue;

            if (rule.has_value) {
                if (i + 1 < argc) rule.action(opts, argv[++i]);
            } else {
                rule.action(opts, nullptr);
            }
            break;
        }
    }

    return opts;
}

} // namespace rfxh::config
