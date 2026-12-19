#include "config/config.hpp"
#include "config/fieldmap.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <tuple>

namespace rfxh::config {

    struct LightPreset {
        const char* name;
        float x, y, z;
    };

    struct ColorMap {
        const char* name;
        const char* code;
    };

    static constexpr LightPreset LIGHT_PRESETS[] = {
        {"top-left", 0.41f, 0.82f, -0.41f},
        {"top-right", -0.41f, 0.82f, -0.41f},
        {"top", 0.00f, 0.89f, -0.45f},
        {"left", 0.82f, 0.41f, -0.41f},
        {"right", -0.82f, 0.41f, -0.41f},
        {"front", 0.00f, 0.00f, -1.00f},
        {"bottom-left", 0.41f, -0.82f, -0.41f},
        {"bottom-right", -0.41f, -0.82f, -0.41f},
    };

    static constexpr ColorMap COLOR_MAP[] = {
        {"red", "31"},
        {"green", "32"},
        {"yellow", "33"},
        {"blue", "34"},
        {"magenta", "35"},
        {"cyan", "36"},
        {"white", "37"},
    };

static void apply_light_preset(Config& cfg, const char* val) {
    for (const auto& preset : LIGHT_PRESETS) {
        if (std::strcmp(val, preset.name) == 0) {
            cfg.light_x = preset.x;
            cfg.light_y = preset.y;
            cfg.light_z = preset.z;
            return;
        }
    }
}

static void apply_label_color(Config& cfg, const char* val ) {
    for (const auto& color : COLOR_MAP) {
        if (std::strcmp(val, color.name) == 0) {
            cfg.label_color = color.code;
            return;
        }
    }
    cfg.label_color = val;
}


static bool starts_with(const char* line, const char* prefix) {
    return std::strncmp(line, prefix, std::strlen(prefix)) == 0;
}

static void parse_line(Config& cfg, const char* line) {
    if (starts_with(line, "label_color=")) {
        apply_label_color(cfg, line + 12);
        return;
    }
    if (starts_with(line, "height=")) {
        cfg.config_height = std::atoi(line + 7);
        return;
    }
    if (starts_with(line, "size=")) {
        cfg.size_scale = static_cast<float>(std::atof(line + 5));
        if (cfg.size_scale < 0.5f) cfg.size_scale = 0.5f;
        if (cfg.size_scale > 5.0f) cfg.size_scale = 5.0f;
        return;
    }
    if (starts_with(line, "speed=")) {
        cfg.config_speed = static_cast<float>(std::atof(line + 6));
        return;
    }
    if (starts_with(line, "spin=")) {
        const char* val = line + 5;
        cfg.config_spin_x = (std::strchr(val, 'x') || std::strchr(val, 'X')) ? 1 : 0;
        cfg.config_spin_y = (std::strchr(val, 'y') || std::strchr(val, 'Y')) ? 1 : 0;
        return;
    }
    if (starts_with(line, "shading=")) {
        cfg.config_shading = line + 8;
        return;
    }
    if (starts_with(line, "separator=")) {
        cfg.config_separator = line + 10;
        return;
    }
    if (starts_with(line, "light=")) {
        apply_light_preset(cfg, line + 6);
        return;
    }

    // Match field name
    Field id = lookup_field(line);
    if (id < F_COUNT && !cfg.field_enabled[id] && cfg.field_count < F_COUNT) {
        cfg.field_enabled[id] = true;
        cfg.field_order[cfg.field_count++] = id;
    }
}

void load_config(Config& cfg) {
    const char* home = std::getenv("HOME");
    if (!home) return;

    char path[512];
    std::snprintf(path, sizeof(path), "%s/.config/fetch/config", home);
    FILE* fp = std::fopen(path, "r");
    if (!fp) return;

    // Config file exists — reset field state
    cfg.field_enabled = {};
    cfg.field_count = 0;

    char buf[256];
    while (std::fgets(buf, sizeof(buf), fp)) {
        // Trim trailing whitespace/newlines
        int len = static_cast<int>(std::strlen(buf));
        while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r' || buf[len-1] == ' '))
            buf[--len] = '\0';

        // Skip leading whitespace
        char* line = buf;
        while (*line == ' ' || *line == '\t') line++;

        // Skip comments and empty lines
        if (*line == '#' || *line == '\0') continue;

        parse_line(cfg, line);
    }
    std::fclose(fp);
}

} // namespace rfxh::config
