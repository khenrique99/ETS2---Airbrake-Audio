#include "legacy_install.h"

#include "config.h"
#include "shared/ini_edit.h"

#include <vector>

namespace aa::legacy {

namespace {

struct TextKey {
    const char *section;
    const char *key;
};

// Chaves de texto (arquivos de som, atalho, modo do painel). As numericas vao por applyConfigToIni.
const TextKey kTextKeys[] = {
    {"brake", "file"}, {"brake", "file_low"}, {"air_release", "file"},
    {"blinker", "file"}, {"ui", "app"},       {"ui", "mode"},
    {"ui", "hotkey"},
};

} // namespace

std::string migrateIni(const std::string &newText, const std::string &oldText) {
    if (oldText.empty() || !ini::get(newText, "meta", "migrated_from").empty()) return std::string();

    std::string text = applyConfigToIni(newText, configFromIni(oldText));

    std::vector<ini::Value> values;
    for (const TextKey &k : kTextKeys) {
        const std::string v = ini::get(oldText, k.section, k.key);
        if (!v.empty()) values.push_back({k.section, k.key, ini::sanitize(v)});
    }
    // O nome da 1.x do atalho de abrir a tela.
    if (ini::get(oldText, "ui", "app").empty()) {
        const std::string webUi = ini::get(oldText, "ui", "web_ui");
        if (!webUi.empty()) values.push_back({"ui", "app", ini::sanitize(webUi)});
    }
    values.push_back({"meta", "migrated_from", "airbrake_audio"});
    return ini::apply(text, values);
}

} // namespace aa::legacy
