#include "plugin.h"
#include "SkyUI.h"
#include "GXTConfig.h"
#include "ConfigHelper.h"
#include "CText.h"
#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>

static safetyhook::InlineHook skyTextGetHook;

std::string GXTConfig::iniPath;
std::unordered_map<std::string, plugin::string_t> GXTConfig::strings;
int GXTConfig::currentLanguage = 0;
bool GXTConfig::ready = false;

static const GxtDefaultEntry kDefaultGxtEntries[] = {
    { "FEL_ENG", "English, , , , " },
    { "FEL_FRE", "French, , , , " },
    { "FEL_GER", "German, , , , " },
    { "FEL_ITA", "Italian, , , , " },
    { "FEL_SPA", "Spanish, , , , " },
    { "FEC_ACC", "Accelerate, , , , " },
    { "FEC_ALW", "Alt. weapon, , , , " },
    { "FEC_ATT", "Attack, , , , " },
    { "FEC_BRA", "Brake, , , , " },
    { "FEC_CAM", "Camera, , , , " },
    { "FEC_CAW", "Fire weapon, , , , " },
    { "FEC_CEN", "Center camera, , , , " },
    { "FEC_CR3", "Crouch (press), , , , " },
    { "FEC_CRE", "Camera / replay, , , , " },
    { "FEC_CWE", "Cycle weapon, , , , " },
    { "FEC_CWL", "Previous weapon, , , , " },
    { "FEC_CWR", "Next weapon, , , , " },
    { "FEC_DK3", "Duck (press), , , , " },
    { "FEC_DUW", "Dive underwater, , , , " },
    { "FEC_ENV", "Enter vehicle, , , , " },
    { "FEC_EXV", "Exit vehicle, , , , " },
    { "FEC_FPC", "First-person camera, , , , " },
    { "FEC_FWE", "Fire weapon, , , , " },
    { "FEC_FWT", "Fire / action, , , , " },
    { "FEC_GAM", "Gang forward, , , , " },
    { "FEC_GER", "Gear / mission, , , , " },
    { "FEC_GPM", "Gang back, , , , " },
    { "FEC_HAB", "Handbrake, , , , " },
    { "FEC_HCA", "Handbrake, , , , " },
    { "FEC_HND", "Handbrake, , , , " },
    { "FEC_HO3", "Horn (press), , , , " },
    { "FEC_HOR", "Horn, , , , " },
    { "FEC_HOV", "Horn / hydraulics, , , , " },
    { "FEC_HRN", "Horn, , , , " },
    { "FEC_INC", "In vehicle, , , , " },
    { "FEC_JMP", "Jump / climb, , , , " },
    { "FEC_JUM", "Jump, , , , " },
    { "FEC_LB",  "Look behind, , , , " },
    { "FEC_LB3", "Look behind (press), , , , " },
    { "FEC_LB4", "Look behind (press), , , , " },
    { "FEC_LL",  "Look left, , , , " },
    { "FEC_LOC", "Lock on, , , , " },
    { "FEC_LOF", "Look / aim, , , , " },
    { "FEC_LOL", "Look left, , , , " },
    { "FEC_LOR", "Look right, , , , " },
    { "FEC_LR",  "Look right, , , , " },
    { "FEC_MCA", "Move camera, , , , " },
    { "FEC_MOV", "Move, , , , " },
    { "FEC_MSC", "Look / aim, , , , " },
    { "FEC_NA",  "-, , , , " },
    { "FEC_ONF", "On foot, , , , " },
    { "FEC_PAU", "Pause, , , , " },
    { "FEC_PKU", "Pick up, , , , " },
    { "FEC_R3",  "Press right stick, , , , " },
    { "FEC_REV", "Reverse, , , , " },
    { "FEC_RL",  "Look left, , , , " },
    { "FEC_RN2", "Run / sprint, , , , " },
    { "FEC_RR",  "Look right, , , , " },
    { "FEC_RS",  "Radio station, , , , " },
    { "FEC_RS3", "Radio (press), , , , " },
    { "FEC_RSC", "Next radio, , , , " },
    { "FEC_RSP", "Previous radio, , , , " },
    { "FEC_RUN", "Sprint, , , , " },
    { "FEC_SET", "Layout, , , , " },
    { "FEC_SM3", "Mission (press), , , , " },
    { "FEC_SMT", "Mission, , , , " },
    { "FEC_STR", "Move / strafe, , , , " },
    { "FEC_SWF", "Swim faster, , , , " },
    { "FEC_TAR", "Target, , , , " },
    { "FEC_THR", "Throttle, , , , " },
    { "FEC_TKN", "Reply: No, , , , " },
    { "FEC_TKP", "Reply: Yes, , , , " },
    { "FEC_TRP", "Trip skip, , , , " },
    { "FEC_TSK", "Trip skip, , , , " },
    { "FEC_TUC", "Turret / camera, , , , " },
    { "FEC_USE", "Action, , , , " },
    { "FEC_VES", "Steer, , , , " },
    { "FEC_ZSI", "Zoom in, , , , " },
    { "FEC_ZSO", "Zoom out, , , , " },
    { "FEDSAS4", "Left/Right: Adjust, , , , " },
    { "FEDSBAC", "B / Circle: Back, , , , " },
    { "FEDSSC1", "Up: Scroll, , , , " },
    { "FEDSSC2", "Down: Scroll, , , , " },
    { "FEDS_AM", "D-pad: Navigate, , , , " },
    { "FEDS_BA", "Y / Triangle: Back, , , , " },
    { "FEDS_SE", "A / Cross: Select, , , , " },
    { "FEDS_ST", "Start: Resume, , , , " },
    { "FEDS_TB", "Back, , , , " },
    { "FEG_DL2", "Delete this photograph?, , , , " },
    { "FEG_HOW", "Take photos with the camera weapon. Enable saving above. Enter opens the gallery., , , , " },
    { "FEH_GAL", "Gallery, Galerie, Galerie, Galleria, Galeria" },
    { "FEH_PS",  "Player, , , , " },
    { "FEH_FIR", "Basic settings, , , , " },
    { "FEH_SEC", "Advanced settings, , , , " },
    { "FEH_LAN", "Language, , , , " },
    { "FEO_LAN", "Language, , , , " },
    { "FEI_BTX", "A / Cross, , , , " },
    { "FEI_BTC", "B / Circle, , , , " },
    { "FEI_BTT", "Y / Triangle, , , , " },
    { "FEI_BTD", "D-pad, , , , " },
    { "FEI_BTU", "D-pad, , , , " },
    { "FEI_STA", "Start, , , , " },
    { "FEI_R1B", "Shoulders, , , , " },
    { "FEI_SEL", "Select, , , , " },
    { "FEI_BAC", "Back, , , , " },
    { "FEI_RES", "Resume, , , , " },
    { "FEI_NAV", "Navigate, , , , " },
    { "FEI_SCR", "Scroll, , , , " },
    { "FEI_ZOO", "Zoom, , , , " },
    { "FE_HLPA", "D-pad: move map, , , , " },
    { "FE_HLPB", "Triggers: zoom, , , , " },
    { "FE_HLPC", "Y / Triangle: back, , , , " },
    { "FE_HLPE", "Y / Triangle: back, , , , " },
    { "FE_HLPF", "Left/Right: photo, , , , " },
    { "FE_HLPG", "D-pad: navigate, , , , " },
    { "FE_HLPH", "A / Cross: select, , , , " },
    { "FE_HLPI", "D-pad: navigate, , , , " },
    { "FE_HLPM", "A / Cross: delete, , , , " },
    { "FE_HLPO", "A / Cross: legend, , , , " },
    { "FE_HLPS", "B / Circle: back, , , , " },
    { "FE_HLPT", "B / Circle: marker, , , , " },
    { "FE_HLPW", "B / Circle: back, , , , " },
    { "SK_SEL",  "Enter / click: select, , , , " },
    { "SK_BACK", "Esc: back, , , , " },
    { "SK_NAV",  "Arrows: navigate, , , , " },
    { "SK_ADJ",  "Left/Right: adjust, , , , " },
    { "SK_SCR",  "Up/Down: scroll, , , , " },
    { "SK_PREV", "Left/Right: photo, , , , " },
    { "SK_DEL",  "Enter: delete, , , , " },
    { "SK_MAP",  "Arrows: move map, , , , " },
    { "SK_ZOOM", "Wheel: zoom, , , , " },
    { "SK_LEG",  "L: legend, , , , " },
    { "SK_MARK", "Right click: marker, , , , " },
    { "SK_KEYE", "Enter / click, , , , " },
    { "SK_KEYB", "Esc, , , , " },
    { "SK_KEYA", "Arrows, , , , " },
    { "SK_KEYZ", "Wheel, , , , " },
    { "SK_NOGI", "GInput unavailable, , , , " },
    { "SK_GCAP", "Could not verify captured photograph, Impossible de verifier la photo, Aufgenommenes Foto konnte nicht geprueft werden, Impossibile verificare la foto scattata, No se pudo verificar la foto capturada" },
    { "SK_GDEL_ERR", "Could not delete photograph, Impossible de supprimer la photo, Foto konnte nicht geloescht werden, Impossibile eliminare la foto, No se pudo eliminar la foto" },
    { "SK_GDEL_OK", "Photograph deleted, Photo supprimee, Foto geloescht, Foto eliminata, Foto eliminada" },
    { "SK_GMISS", "Photograph no longer exists, La photo n'existe plus, Foto ist nicht mehr vorhanden, La foto non esiste piu, La foto ya no existe" },
    { "SK_GLOAD_ERR", "This photograph could not be loaded, Impossible de charger cette photo, Foto konnte nicht geladen werden, Impossibile caricare la foto, No se pudo cargar esta foto" },
    { "SK_GDEL_Q", "Are you sure you want to delete this photo?, Voulez-vous vraiment supprimer cette photo ?, Dieses Foto wirklich loeschen?, Vuoi davvero eliminare questa foto?, Seguro que quieres eliminar esta foto?" },
    { "SK_GSAVE_Q", "Do you wish to save this photograph?, Voulez-vous enregistrer cette photo ?, Moechtest du dieses Foto speichern?, Vuoi salvare questa foto?, Quieres guardar esta foto?" },
    { "SK_GYES", "YES, OUI, JA, SI, SI" },
    { "SK_GNO", "NO, NON, NEIN, NO, NO" },
    { "SK_GTITL", "Gallery, Galerie, Galerie, Galleria, Galeria" },
    { "SK_GSAVE_OK", "Save Successful. Select OK to continue., Enregistrement reussi. Selectionnez OK pour continuer., Speichern erfolgreich. OK zum Fortfahren waehlen., Salvataggio riuscito. Seleziona OK per continuare., Guardado correcto. Selecciona ACEPTAR para continuar." },
    { "SK_GOK", "OK, OK, OK, OK, ACEPTAR" },
    { "SK_GSEL", "SELECT, SELECTIONNER, AUSWAEHLEN, SELEZIONA, SELECCIONAR" },
    { "SK_GDEL", "DELETE, SUPPRIMER, LOESCHEN, ELIMINA, ELIMINAR" },
    { "SK_GUD", "MOVE, DEPLACER, BEWEGEN, SPOSTA, MOVER" },
    { "SK_GSKB", "SKIP BACK, PHOTO PRECEDENTE, ZURUECKSPRINGEN, SALTA INDIETRO, SALTAR ATRAS" },
    { "SK_GSKF", "SKIP FORWARD, PHOTO SUIVANTE, VORWAERTSSPRINGEN, SALTA AVANTI, SALTAR ADELANTE" },
    { "SK_GSCR", "SCROLL, DEFILER, SCROLLEN, SCORRI, DESPLAZAR" },
    { "SK_GSAVED", "Photograph saved, Photo enregistree, Foto gespeichert, Foto salvata, Foto guardada" },
    { "SK_GSAVE_ERR", "Could not save photograph, Impossible d'enregistrer la photo, Foto konnte nicht gespeichert werden, Impossibile salvare la foto, No se pudo guardar la foto" },
    { "SK_GREM_OK", "Photo removed successfully. Select OK to continue., Photo supprimee. Selectionnez OK pour continuer., Foto entfernt. OK zum Fortfahren waehlen., Foto eliminata. Seleziona OK per continuare., Foto eliminada. Selecciona ACEPTAR para continuar." },
    { "SK_GDEL_TITL", "Delete Photo, Supprimer la photo, Foto loeschen, Elimina foto, Eliminar foto" },
    { "SK_DONE", "ONE PHOTO, UNE PHOTO, EIN FOTO, UNA FOTO, UNA FOTO" },
    { "SK_DALL", "ALL PHOTOS, TOUTES LES PHOTOS, ALLE FOTOS, TUTTE LE FOTO, TODAS LAS FOTOS" },
    { "SK_GDEL_CHOICE", "Do you wish to delete one photograph or all photographs from your Gallery?, Voulez-vous supprimer une photo ou toutes les photos de votre galerie ?, Ein Foto oder alle Fotos aus der Galerie loeschen?, Vuoi eliminare una foto o tutte le foto dalla galleria?, Quieres eliminar una foto o todas las fotos de la galeria?" },
    { "SK_GDEL_ALL_Q", "Are you sure you wish to delete all photographs?, Voulez-vous vraiment supprimer toutes les photos ?, Wirklich alle Fotos loeschen?, Vuoi davvero eliminare tutte le foto?, Seguro que quieres eliminar todas las fotos?" },
    { "SK_GDEL_ONE_Q", "Are you sure you wish to delete this photograph?, Voulez-vous vraiment supprimer cette photo ?, Dieses Foto wirklich loeschen?, Vuoi davvero eliminare questa foto?, Seguro que quieres eliminar esta foto?" },
    { "FEH_BRI", "Brief, , , , " },
    { "FEH_MAP", "Map, , , , " },
    { "FEH_STA", "Stats, , , , " },
    { "SK_GRF",  "Graphismes, , , , " },
    { "SK_GRD",  "Grafik, , , , " },
    { "SK_GRI",  "Grafica, , , , " },
    { "SK_GRS",  "Graficos, , , , " },
    { "SK_GRA",  "Graphics, Graphismes, Grafik, Grafica, Gr\xC3\xA1" "ficos" },
    { "SK_CTY",  "Controller Pad, Manette, Gamepad, Controller, Mando" },
    { "SK_CPAD", "CONTROLLER PAD, MANETTE, CONTROLLER PAD, PANNELLO DI CONTROLLO, PANEL CONTROLADOR" },
    { "SK_PS",   "PLAYSTATION, , , , " },
    { "SK_XBOX", "XBOX, , , , " },
    { "SK_SCP_ON", "SAVE CAMERA PHOTOS ON, , , , " },
    { "SK_SCP_OFF", "SAVE CAMERA PHOTOS OFF, , , , " },
    { "FET_CTL", "Controller Setup, , , , " },
    { "FEC_CCF", "Configuration, , , , " },
    { "FEC_CDP", "Display, , , , " },
    { "FEC_VIB", "Vibration, , , , " },
    { "FEC_RED", "Redefine Controls, , , , " },
    { "FEC_MOU", "Mouse Settings, , , , " },
    { "FET_DEF", "Restore Defaults, , , , " },
    { "FET_LAN", "Language, Langue, Sprache, Lingua, Idioma" },
    { "FEH_LOA", "Load, , , , " },
    { "FEH_CON", "Controls, , , , " },
    { "FEH_DIS", "Display, , , , " },
    { "FEH_AUD", "Audio, Audio, Audio, Audio, Audio" },
    { "SK_ASPR", "Aspect Ratio, Format d'image, Seitenverh\xC3\xA4ltnis, Rapporto d'aspetto, Relaci\xC3\xB3n de aspecto" },
    { "SKLANG",  "Language, Langue, Sprache, Lingua, Idioma" },
    { "SKCTRL",  "Controller, Manette, Steuerung, Comandi, Mando" },
    { "SK_MODC", "Mod Configuration, Configuration des mods, Mod-Konfiguration, Configurazione mod, Configuraci\xC3\xB3n de mods" },
    { "SK_MODL", "Mod Config, Config. mods, Mod-Konfig., Config. mod, Config. mods" },
    { "SK_MLEL", "Enable Logging, Activer la journalisation, Protokollierung aktivieren, Attiva registrazione, Activar registro" },
    { "SK_MLLF", "Log Immediate Flush, \xC3\x89" "criture imm\xC3\xA9" "diate du journal, Protokoll sofort schreiben, Scrittura immediata del registro, Escritura inmediata del registro" },
    { "SK_MLLS", "Log Maximum Size, Taille maximale du journal, Maximale Protokollgr\xC3\xB6\xC3\x9F" "e, Dimensione massima registro, Tama\xC3\xB1o m\xC3\xA1ximo del registro" },
    { "SK_MLRR", "Refresh Modifications, Actualiser les modifications, Modifikationen aktualisieren, Aggiorna modifiche, Actualizar modificaciones" },
    { "SK_MLRA", "Automatic Refresh, Actualisation automatique, Automatische Aktualisierung, Aggiornamento automatico, Actualizaci\xC3\xB3n autom\xC3\xA1tica" },
    { "SK_MLMM", "Modifications, Modifications, Modifikationen, Modifiche, Modificaciones" }
};

static std::string TrimSpaces(std::string_view sv) {
    size_t start = 0, end = 0;

    start = sv.find_first_not_of(" \t\r\n");
    if (start == std::string_view::npos) {
        return "";
    }
    end = sv.find_last_not_of(" \t\r\n");
    return std::string(sv.substr(start, end - start + 1));
}

static std::string PickLanguageToken(const std::string& csv, int language) {
    std::string fallback, selected;
    size_t pos = 0, comma = 0;
    int col = 0;
    std::string token;

    if (language < 0 || language > 4) {
        language = 0;
    }

    while (col <= 4) {
        comma = csv.find(',', pos);
        if (comma == std::string::npos) {
            token = TrimSpaces(std::string_view(csv).substr(pos));
        }
        else {
            token = TrimSpaces(std::string_view(csv).substr(pos, comma - pos));
        }
        if (col == 0) {
            fallback = token;
        }
        if (col == language) {
            selected = token;
            break;
        }
        if (comma == std::string::npos) {
            break;
        }
        pos = comma + 1;
        ++col;
    }

    return selected.empty() ? fallback : selected;
}

static plugin::string_t EncodeGxtString(std::string_view utf8) {
    plugin::string_t encoded;
    size_t i = 0;
    uint32_t code = 0;
    unsigned n = 0;
    uint32_t minimum = 0;
    unsigned char b = 0;
    bool tag = false, valid = true;
    plugin::char_t c = 0;

    while (i < utf8.size()) {
        code = static_cast<unsigned char>(utf8[i++]);
        n = 0;
        minimum = 0;
        valid = true;

        if (code >= 0xC2 && code <= 0xDF) {
            code &= 31;
            n = 1;
            minimum = 0x80;
        }
        else if (code >= 0xE0 && code <= 0xEF) {
            code &= 15;
            n = 2;
            minimum = 0x800;
        }
        else if (code >= 0xF0 && code <= 0xF4) {
            code &= 7;
            n = 3;
            minimum = 0x10000;
        }
        else if (code >= 0x80) {
            valid = false;
        }

        if (valid && i + n <= utf8.size()) {
            while (n--) {
                b = static_cast<unsigned char>(utf8[i++]);
                if ((b & 0xC0) != 0x80) {
                    valid = false;
                    break;
                }
                code = (code << 6) | (b & 63);
            }
        }
        else {
            valid = false;
        }

        if (!valid || code < minimum || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF) || code == 0) {
            continue;
        }

        if (code == U'~') {
            tag = !tag;
        }
        c = static_cast<plugin::char_t>(code <= 255 ? code : U'?');
        if (!tag) {
            auto it = plugin::table.find(c);
            if (it != plugin::table.end()) {
                c = it->second;
            }
        }
        encoded.push_back(c);
    }

    return encoded;
}

bool GXTConfig::IsOwnedKey(const char* key) {
    return key && (
        std::strncmp(key, "SK_", 3) == 0 ||
        std::strncmp(key, "FEI_", 4) == 0 ||
        std::strcmp(key, "SKLANG") == 0 ||
        std::strcmp(key, "SKCTRL") == 0
    );
}

static bool IsMissingNativeGxt(const plugin::char_t* text) {
    if (!text || !text[0]) {
        return true;
    }
#if defined(GTASA)
    return std::strstr(text, "missing") != nullptr;
#else
    return std::wcsstr(text, L"missing") != nullptr;
#endif
}

void GXTConfig::Init() {
    ConfigHelper cfg("");

    if (iniPath.empty()) {
        iniPath = PLUGIN_PATH("SkyUI\\skyui_gxt.ini");
    }
    cfg = ConfigHelper(iniPath);
    if (!cfg.Exists()) {
        GenerateDefault();
    }
}

void GXTConfig::GenerateDefault() {
    ConfigHelper cfg(iniPath);
    size_t i = 0;

    for (i = 0; i < sizeof(kDefaultGxtEntries) / sizeof(kDefaultGxtEntries[0]); ++i) {
        cfg.WriteString("GXT", kDefaultGxtEntries[i].key, kDefaultGxtEntries[i].values,
            i == 0 ? "Comma-separated values: american, french, german, italian, spanish" : nullptr);
    }
    cfg.Format("; SkyUI GXT overrides and custom keys\n; Format: KEY = american, french, german, italian, spanish");
}

void GXTConfig::Load(int language) {
    std::vector<char> sectionBuf(65536, '\0');
    const char* p = nullptr;
    const char* eq = nullptr;
    size_t i = 0, len = 0;
    std::string key, val, picked;

    Init();
    strings.clear();
    currentLanguage = language;

    for (i = 0; i < sizeof(kDefaultGxtEntries) / sizeof(kDefaultGxtEntries[0]); ++i) {
        picked = PickLanguageToken(kDefaultGxtEntries[i].values, language);
        strings[kDefaultGxtEntries[i].key] = EncodeGxtString(picked);
    }

    if (GetPrivateProfileSectionA("GXT", sectionBuf.data(), static_cast<DWORD>(sectionBuf.size()), iniPath.c_str()) > 0) {
        p = sectionBuf.data();
        while (*p) {
            len = std::strlen(p);
            eq = std::strchr(p, '=');
            if (eq && eq > p) {
                key = TrimSpaces(std::string_view(p, static_cast<size_t>(eq - p)));
                val = TrimSpaces(std::string_view(eq + 1));
                if (!key.empty()) {
                    picked = PickLanguageToken(val, language);
                    strings[key] = EncodeGxtString(picked);
                }
            }
            p += len + 1;
        }
    }

    ready = true;
}

void GXTConfig::Clear() {
    strings.clear();
    ready = false;
}

const plugin::char_t* GXTConfig::TryGet(const char* key) {
    if (!ready) {
        Load(currentLanguage);
    }
    auto it = strings.find(key ? key : "");
    if (it != strings.end()) {
        return it->second.c_str();
    }
    return nullptr;
}

const plugin::char_t* GXTConfig::Get(const char* key) {
    const plugin::char_t* found = nullptr;
    const plugin::char_t* nativeText = nullptr;

    if (IsOwnedKey(key)) {
        found = TryGet(key);
        if (found) {
            return found;
        }
    }

    nativeText = TheText.Get(key ? key : "");
    if (!IsMissingNativeGxt(nativeText)) {
        return nativeText;
    }

    found = TryGet(key);
    return found ? found : nativeText;
}

static const plugin::char_t* __fastcall HookedTextGet(CText* text, void*, const char* key) {
    const plugin::char_t* overrideText = nullptr;
    const plugin::char_t* nativeText = nullptr;
#if defined(GTASA)
    const plugin::char_t* nativeDelete = nullptr;
    size_t i = 0;
#endif

    if (FrontEndMenuManager.m_bMenuActive) {
#if defined(GTASA)
        nativeDelete = NativePages::DeletePageText(key);
        if (nativeDelete) {
            return nativeDelete;
        }
        if (SkyUI::modLoader &&
            FrontEndMenuManager.m_nCurrentMenuPage == SkyUI::MENUPAGE_MODLOADER &&
            key) {
            for (i = 0; i < sizeof(SkyUI::kModLoaderKeyTranslations) / sizeof(SkyUI::kModLoaderKeyTranslations[0]); ++i) {
                if (std::strcmp(key, SkyUI::kModLoaderKeyTranslations[i].nativeKey) == 0) {
                    return GXTConfig::Get(SkyUI::kModLoaderKeyTranslations[i].translatedKey);
                }
            }
        }
#endif
        if (GXTConfig::IsOwnedKey(key)) {
            overrideText = GXTConfig::TryGet(key);
            if (overrideText) {
                return overrideText;
            }
        }

        nativeText = skyTextGetHook.thiscall<const plugin::char_t*>(text, key);
        if (!IsMissingNativeGxt(nativeText)) {
            return nativeText;
        }

        overrideText = GXTConfig::TryGet(key);
        if (overrideText) {
            return overrideText;
        }
        return nativeText;
    }

    return skyTextGetHook.thiscall<const plugin::char_t*>(text, key);
}

void GXTConfig::InstallHook() {
#if defined(GTA3)
    constexpr uintptr_t textGetAddr = 0x52C5A0;
#elif defined(GTAVC)
    constexpr uintptr_t textGetAddr = 0x584F30;
#elif defined(GTASA)
    constexpr uintptr_t textGetAddr = 0x6A0050;
#endif
    skyTextGetHook = safetyhook::create_inline(
        reinterpret_cast<void*>(textGetAddr),
        reinterpret_cast<void*>(HookedTextGet)
    );
}
