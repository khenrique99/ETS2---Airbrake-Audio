#pragma once
// Compatibilidade com o nome antigo do projeto (Airbrake Audio: airbrake_audio.dll/.ini e a pasta
// airbrake_audio\ de sons). Sem Windows: so mexe em texto, entao roda nos testes.
#include <string>

namespace aa::legacy {

constexpr const wchar_t *kDllName = L"airbrake_audio.dll";
constexpr const wchar_t *kIniName = L"airbrake_audio.ini";
constexpr const wchar_t *kSoundFolder = L"airbrake_audio\\";

// Texto novo do trailer_sounds.ini com os ajustes do airbrake_audio.ini antigo aplicados (so as chaves
// que o arquivo antigo tem; o resto fica como no novo, comentarios preservados). Grava o marcador
// [meta] migrated_from para fazer isso uma vez so. Vazio quando nao ha nada a fazer: .ini antigo vazio
// ou migracao ja feita.
std::string migrateIni(const std::string &newText, const std::string &oldText);

} // namespace aa::legacy
