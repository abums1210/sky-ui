#include "MenuScreens.h"
#include "SkyUI.h"

#ifdef GTAVC
void MenuScreens::SwitchCurrentScreenHack(CMenuManager* _this, uint32_t curr, uint32_t dest) {
    auto& currScreen = aScreens[curr];
    auto& destScreen = SkyUI::aNewScreens[dest];
    auto& prevScreen = SkyUI::previousScreens[curr];

    prevScreen = currScreen;
    currScreen = destScreen;

    MenuNav::SwitchMenuPage(_this, curr, true);
}

void MenuScreens::RestoreAllScreenHacks(CMenuManager* _this, bool switchPage) {
    int32_t entry = 0;

    for (auto& it : SkyUI::previousScreens) {
        auto& prevScreen = it.second;
        auto& currScreen = aScreens[it.first];

        if (_this->m_nCurrentMenuPage == it.first)
            entry = it.second.m_nParentEntry;

        currScreen = prevScreen;
    }
    SkyUI::previousScreens = {};

    if (switchPage) {
        MenuNav::SwitchMenuPage(_this, _this->m_nCurrentMenuPage, true);
        _this->m_nCurrentMenuEntry = entry;
    }
}

bool MenuScreens::IsCurrentScreenCustom(CMenuManager* _this) {
    auto prev = SkyUI::previousScreens.find(_this->m_nCurrentMenuPage);

    return prev != SkyUI::previousScreens.end();
}
#endif

void MenuScreens::AddEntry(uint32_t screen, uint32_t entry, uint32_t action, const char* entryName, uint32_t targetScreen, uint32_t orientation) {
    if (screen >= NUM_MENU_PAGES || entry >= NUM_ENTRIES || !entryName ||
        strlen(entryName) >= sizeof(aScreens[screen].m_aEntries[entry].m_EntryName))
        return;

    aScreens[screen].m_aEntries[entry].m_nAction = action;
    strcpy(aScreens[screen].m_aEntries[entry].m_EntryName, entryName);
    aScreens[screen].m_aEntries[entry].m_nSaveSlot = 0;
    aScreens[screen].m_aEntries[entry].m_nTargetMenu = targetScreen;
    SkyUI::menuOptionOrientationsMap[action] = orientation;
}

void MenuScreens::Configure() {
    static bool menuConfigured = false;
    int i = 0, j = 0;
    bool menuPage = true;

    if (menuConfigured)
        return;

#ifdef GTASA
    aScreens = plugin::patch::Get<CMenuScreen*>(0x576B37 + 1);
#endif

    for (i = 0; i < NUM_MENU_PAGES; i++) {
        for (j = 0; j < NUM_ENTRIES; j++) {
#ifdef GTAVC
            if (aScreens[i].m_aEntries[j].m_nX != 0 && aScreens[i].m_aEntries[j].m_nAlign == 1)
                aScreens[i].m_aEntries[j].m_nX += 42;

            if (i == MENUPAGE_STATS) {
                aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
                continue;
            }
#endif
#ifdef GTASA
            if (i == SkyUI::MENUPAGE_GALLERY) {
                aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                aScreens[i].m_aEntries[j].m_EntryName[0] = '\0';
                aScreens[i].m_aEntries[j].m_nSaveSlot = 0;
                aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
            }
#endif
            menuPage = true;
#ifndef GTAVC
            menuPage = i != MENUPAGE_CHOOSE_LOAD_SLOT && i != MENUPAGE_CHOOSE_DELETE_SLOT;
#endif
            if ((!strcmp(aScreens[i].m_aEntries[j].m_EntryName, "FEDS_TB") && menuPage) ||
                (!strcmp(aScreens[i].m_aEntries[j].m_EntryName, "FET_DEF") && i != MENUPAGE_CONTROLLER_PC)) {
                aScreens[i].m_aEntries[j].m_nAction = MENUACTION_NOTHING;
                aScreens[i].m_aEntries[j].m_EntryName[0] = '\0';
                aScreens[i].m_aEntries[j].m_nSaveSlot = 0;
                aScreens[i].m_aEntries[j].m_nTargetMenu = MENUPAGE_NONE;
            }
        }
    }

#ifdef GTA3
    for (auto& it : SkyUI::tabs) {
        aScreens[it.targetPage].m_nPreviousPage = it.targetPage;
        aScreens[it.targetPage].m_nPreviousGamePage = it.targetPage;
    }

    aScreens[MENUPAGE_EXIT].m_nPreviousPage = MENUPAGE_NEW_GAME;
    aScreens[MENUPAGE_EXIT].m_nPreviousGamePage = MENUPAGE_NEW_GAME;
    aScreens[MENUPAGE_EXIT].m_nParentEntry = 3;
    aScreens[MENUPAGE_EXIT].m_nParentGameEntry = 3;
#else
    for (auto& it : SkyUI::tabs) {
        aScreens[it.targetPage].m_nPreviousPage = it.targetPage;
    }

    strcpy(aScreens[MENUPAGE_EXIT].m_ScreenName, "FEP_QUI");
    aScreens[MENUPAGE_EXIT].m_nPreviousPage = MENUPAGE_NEW_GAME;
    aScreens[MENUPAGE_EXIT].m_nParentEntry = 3;
#endif

#ifdef GTAVC
    aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[4].m_nAction = MENUACTION_RADIO;
    strcpy(aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[4].m_EntryName, "FEA_RSS");

    aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[5].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[5].m_EntryName[0] = '\0';
    aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[6].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_SOUND_SETTINGS].m_aEntries[6].m_EntryName[0] = '\0';

    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nAlign = 1;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nX = 0;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[8].m_nY = 0;
#endif

    strcpy(aScreens[MENUPAGE_NEW_GAME].m_ScreenName, "FEH_LOA");
    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_ScreenName, "FEH_CON");

    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAction = MENUACTION_CHANGEMENU;
#ifdef GTA3
    strcpy(aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_EntryName, "FEM_QT");
#else
    strcpy(aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_EntryName, "FEP_QUI");
#endif
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nSaveSlot = 0;
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nTargetMenu = MENUPAGE_EXIT;
#if defined(GTASA) || defined(GTAVC)
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nX = 0;
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nY = 0;

#ifdef GTAVC
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAlign = 0;
#else
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[3].m_nAlign = 1;
#endif
#endif

#ifdef GTA3
    strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FET_LAN");
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_CHANGEMENU;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_LANGUAGE_SETTINGS;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousGamePage = MENUPAGE_DISPLAY_SETTINGS;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 8;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentGameEntry = 8;

#if SKYUI_IS_LCS
    strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FET_LAN");
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = SkyUI::MENUACTION_CHANGELANG;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_NONE;

    for (i = 0; i < 6; ++i) {
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[i].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[i].m_EntryName[0] = '\0';
    }

    aScreens[MENUPAGE_SKIN_SELECT].m_aEntries[0].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_SKIN_SELECT].m_aEntries[0].m_EntryName[0] = '\0';
#endif
#elif defined(GTAVC)
    strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName, "FEH_LAN");
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_CHANGEMENU;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_LANGUAGE_SETTINGS;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nX = 320;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nY = 290;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAlign = 0;

    strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_EntryName, "FEH_SEC");
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nAction = SkyUI::MENUACTION_SWITCH_DISPLAY_ADVANCED;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nTargetMenu = 0;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nX = 0;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nY = 0;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[9].m_nAlign = 0;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 8;
#elif defined(GTASA)
    strcpy(aScreens[SkyUI::MENUPAGE_GALLERY].m_ScreenName, "FEH_GAL");
    aScreens[SkyUI::MENUPAGE_GALLERY].m_nPreviousPage = SkyUI::MENUPAGE_GALLERY;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_nParentEntry = 6;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nAction = MENUACTION_LANG_ENG;
    strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_EntryName, "FEL_ENG");
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nX = 320;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nY = 140;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[0].m_nAlign = 0;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nAction = MENUACTION_LANG_FRE;
    strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_EntryName, "FEL_FRE");
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nX = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nY = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[1].m_nAlign = 0;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nAction = MENUACTION_LANG_GER;
    strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_EntryName, "FEL_GER");
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nX = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nY = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[2].m_nAlign = 0;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nAction = MENUACTION_LANG_ITA;
    strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_EntryName, "FEL_ITA");
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nX = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nY = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[3].m_nAlign = 0;

    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nAction = MENUACTION_LANG_SPA;
    strcpy(aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_EntryName, "FEL_SPA");
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nX = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nY = 0;
    aScreens[MENUPAGE_LANGUAGE_SETTINGS].m_aEntries[4].m_nAlign = 0;

    strcpy(aScreens[MENUPAGE_DISPLAY_ADVANCED].m_ScreenName, SkyUI::skyOgTab ? "FEH_DIS" : "SK_GRA");
    if (SkyUI::skyOgTab)
        aScreens[MENUPAGE_DISPLAY_ADVANCED].m_nPreviousPage = MENUPAGE_DISPLAY_SETTINGS;
    aScreens[MENUPAGE_DISPLAY_ADVANCED].m_nParentEntry = 0;

    strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_EntryName, "SKLANG");
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAction = SkyUI::MENUACTION_CHANGELANG;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nX = 0;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nY = 0;
    aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[6].m_nAlign = 1;

    if (SkyUI::skyOgTab) {
        strcpy(aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_EntryName, "FEH_SEC");
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAction = MENUACTION_CHANGEMENU;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nTargetMenu = MENUPAGE_DISPLAY_ADVANCED;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nX = 320;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nY = 350;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAlign = 0;
    } else {
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nTargetMenu = MENUPAGE_NONE;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nX = 0;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[7].m_nY = 0;
    }

    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nSaveSlot = 0;
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nAlign = 0;
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nX = 0;
    aScreens[MENUPAGE_CHOOSE_LOAD_SLOT].m_aEntries[9].m_nY = 0;

    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nSaveSlot = 0;
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nAlign = 0;
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nX = 0;
    aScreens[MENUPAGE_CHOOSE_DELETE_SLOT].m_aEntries[9].m_nY = 0;

    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_EntryName[0] = '\0';
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nSaveSlot = 0;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nAlign = 0;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nX = 0;
    aScreens[MENUPAGE_CHOOSE_SAVE_SLOT].m_aEntries[9].m_nY = 0;
#endif

#ifdef GTASA
    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_EntryName, "FEC_RED");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nTargetMenu = MENUPAGE_REDEFINE_CONTROLS;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nAction = MENUACTION_CHANGEMENU;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nSaveSlot = 11;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].pad = 0;

    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_EntryName, "FEC_MOU");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nTargetMenu = MENUPAGE_MOUSE_SETTINGS;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nAction = MENUACTION_CHANGEMENU;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nSaveSlot = 11;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].pad = 0;

    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_EntryName, "SKCTRL");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nTargetMenu = SkyUI::MENUPAGE_CONTROLLER_PS2;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nAction = MENUACTION_CHANGEMENU;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nSaveSlot = 11;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].pad = 0;

    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_EntryName, "FET_DEF");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nAction = MENUACTION_RESTOREDEF;
#else
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nTargetMenu = MENUPAGE_MOUSE_SETTINGS;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nAction = MENUACTION_CHANGEMENU;

    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_EntryName, "FET_CTL");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nTargetMenu = SkyUI::MENUPAGE_CONTROLLER_PS2;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nAction = MENUACTION_CHANGEMENU;

    strcpy(aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_EntryName, "FET_DEF");
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nTargetMenu = MENUPAGE_NONE;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nAction = MENUACTION_RESTOREDEF;
#endif

#ifdef GTAVC
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nX = 320;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[0].m_nY = 160;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nX = 0;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[1].m_nY = 0;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nX = 0;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[2].m_nY = 0;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nX = 0;
    aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[3].m_nY = 0;
#endif

#ifdef GTASA
    for (i = 0; i < 4; ++i) {
        auto& entry = aScreens[MENUPAGE_CONTROLLER_PC].m_aEntries[i];
        entry.m_nX = 72;
        entry.m_nY = 160 + (i * 32);
        entry.m_nAlign = 1;
    }
#endif

    aScreens[MENUPAGE_KEYBOARD_CONTROLS].m_nParentEntry = 0;
#ifdef GTA3
    aScreens[MENUPAGE_KEYBOARD_CONTROLS].m_nParentGameEntry = 0;
#endif
    aScreens[MENUPAGE_MOUSE_SETTINGS].m_nParentEntry = 1;
#ifdef GTA3
    aScreens[MENUPAGE_MOUSE_SETTINGS].m_nParentGameEntry = 1;
#endif

    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2] = {};
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_nParentEntry = 2;
#ifdef GTA3
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_nParentGameEntry = 2;
#endif
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_nPreviousPage = MENUPAGE_CONTROLLER_PC;
#ifdef GTA3
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_nPreviousGamePage = MENUPAGE_CONTROLLER_PC;
#endif

    strcpy(aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_ScreenName, "FET_CTL");
    strcpy(aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_EntryName, "FEC_CCF");
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAction = SkyUI::MENUACTION_CONTROLLER_CONFIG;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nTargetMenu = MENUPAGE_NONE;

    strcpy(aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_EntryName, "FEC_CDP");
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nAction = SkyUI::MENUACTION_CONTROLLER_DISPLAY;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nTargetMenu = MENUPAGE_NONE;

    strcpy(aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_EntryName, "FEC_VIB");
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nAction = SkyUI::MENUACTION_CONTROLLER_VIBRATION;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nTargetMenu = MENUPAGE_NONE;

#if defined(GTAVC) || defined(GTASA)
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nX = 40;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nY = 76;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nAlign = 1;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nX = 0;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nY = 0;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[1].m_nAlign = 1;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nX = 0;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nY = 0;
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[2].m_nAlign = 1;

#ifdef GTAVC
    aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0].m_nX += 42;
#else
    for (i = 0; i < 3; ++i) {
        aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[i].m_nX = 40;
        aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[i].m_nY = 90 + i * 24;
    }
#ifdef GTASA
    {
        auto& controllerTypeEntry = aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[3];
        controllerTypeEntry = {};
        strcpy(controllerTypeEntry.m_EntryName, "FEC_RED");
        controllerTypeEntry.m_nAction = SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE;
        controllerTypeEntry.m_nTargetMenu = MENUPAGE_NONE;
        controllerTypeEntry.m_nSaveSlot = 11;
        controllerTypeEntry.pad = 0;
        controllerTypeEntry.m_nX = 40;
        controllerTypeEntry.m_nY = 162;
        controllerTypeEntry.m_nAlign = 1;

        const auto skyControllerPadEntry = aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[3];
        for (i = 3; i > 0; --i)
            aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[i] =
                aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[i - 1];
        aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[0] = skyControllerPadEntry;
        for (i = 0; i < 4; ++i) {
            auto& entry = aScreens[SkyUI::MENUPAGE_CONTROLLER_PS2].m_aEntries[i];
            entry.m_nX = 40;
            entry.m_nY = 90 + i * 24;
            entry.m_nAlign = 1;
        }
    }
#endif
#endif
#endif

#if SKYUI_GTA3_MAP
    if (!SkyUI::menuMap) {
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_EntryName[0] = '\0';
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nAction = MENUACTION_NOTHING;
        aScreens[MENUPAGE_DISPLAY_SETTINGS].m_aEntries[8].m_nTargetMenu = MENUPAGE_NONE;
    }
#endif

#ifdef GTASA
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_EntryName[0] = '\0';
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_nAction = MENUACTION_NOTHING;
    aScreens[MENUPAGE_NEW_GAME].m_aEntries[4].m_nTargetMenu = MENUPAGE_NONE;
#endif

    menuConfigured = true;
}

uint8_t MenuScreens::ProcessOptions(CMenuManager* _this, int8_t arrows, bool* back, bool enter) {
    int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[_this->m_nCurrentMenuEntry].m_nAction;
    int next = 0;
    uint8_t result = 0;
#ifdef GTASA
    int oldSelection = 0;
#endif

    switch (action) {
#ifdef GTASA
        case SkyUI::MENUACTION_SKYUI_ASPECT:
            if (arrows != 0) {
                oldSelection = SkyUI::menuSettings.selection;
                SkyUI::menuSettings.selection = 4;
                SkyUI::menuSettings.StepSelectedOption(arrows);
                SkyUI::menuSettings.selection = oldSelection;
            }
            return 1;
#endif
        case SkyUI::MENUACTION_CONTROLLER_CONFIG:
            if (!Input::ControllerSystemAvailable()) return 1;
            next = (static_cast<int>(SkyUI::prefsConfigSetup) + 1) + (arrows < 0 ? -1 : 1);
            if (next < 1) next = 2;
            if (next > 2) next = 1;
            SkyUI::prefsConfigSetup = next - 1;
            SkyUI::configLayout = 0;
            SkyUI::SetFocus();
            SkyUI::SaveSettings();
            return 1;
        case SkyUI::MENUACTION_CONTROLLER_DISPLAY:
            SkyUI::prefsDisplayOnFootInCar ^= true;
            return 1;
        case SkyUI::MENUACTION_CONTROLLER_VIBRATION:
            SkyUI::prefsVibration = !SkyUI::prefsVibration;
            SkyUI::SetFocus();
            return 1;
#ifdef GTASA
        case SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE:
            HelpPrompts::controllerPlayStationButtons = !HelpPrompts::controllerPlayStationButtons;
            SkyUI::SaveSettings();
            SkyUI::SetFocus();
            return 1;
#endif
#ifdef GTAVC
        case SkyUI::MENUACTION_SWITCH_DISPLAY_ADVANCED:
            if (IsCurrentScreenCustom(_this))
                RestoreAllScreenHacks(_this, true);
            else
                SwitchCurrentScreenHack(_this, MENUPAGE_DISPLAY_SETTINGS, SkyUI::MENUPAGE_DISPLAY_ADVANCED);
            return 1;
#endif
        case SkyUI::MENUACTION_CHANGELANG:
            if (arrows < 0)
                _this->m_nPrefsLanguage--;
            else
                _this->m_nPrefsLanguage++;

            if (_this->m_nPrefsLanguage < 0)
                _this->m_nPrefsLanguage = 4;
            if (_this->m_nPrefsLanguage > 4)
                _this->m_nPrefsLanguage = 0;

#ifdef GTA3
            _this->m_bFrontEnd_ReloadObrTxtGxt = true;
            _this->InitialiseChangedLanguageSettings();
#elif defined(GTASA)
            _this->m_nPrefsPrevLanguage = static_cast<int8_t>(0x9D);
            _this->m_bReinitLanguageSettings = true;
            SkyUI::pendingLanguageReinit = true;
            SkyUI::UpdateText(_this);
            SkyUI::previousLanguage = _this->m_nPrefsLanguage;
#else
            _this->m_bFrontEnd_ReloadObrTxtGxt = true;
#endif
            SkyUI::SaveSettings();
            return 1;
        default:
            result = SkyUI::menuOptionCallbacks.Invoke(action, arrows, back, enter);
            if (result) return result;
            break;
    }

    return 0;
}

const plugin::char_t* MenuScreens::ProcessOptionStrings(CMenuManager* _this, int32_t i) {
    const plugin::char_t* str = nullptr, *out = nullptr;
    int32_t action = aScreens[_this->m_nCurrentMenuPage].m_aEntries[i].m_nAction;
#ifdef GTASA
    static std::string aspectLabel;
#endif

    SkyUI::currentEntryOnLoopHackyHacky = i;

    switch (action) {
        case SkyUI::MENUACTION_CONTROLLER_CONFIG:
            if (!Input::ControllerSystemAvailable()) { str = GXTConfig::Get("SK_NOGI"); break; }
#ifdef GTASA
            str = plugin::FormatStatic("%s %d", GXTConfig::Get("FEC_SET"), SkyUI::prefsConfigSetup + 1);
#else
            str = plugin::FormatStatic(L"%ls %d", GXTConfig::Get("FEC_SET"), SkyUI::prefsConfigSetup + 1);
#endif
            break;
        case SkyUI::MENUACTION_CONTROLLER_DISPLAY:
            str = SkyUI::prefsDisplayOnFootInCar ? GXTConfig::Get("FEC_INC") : GXTConfig::Get("FEC_ONF");
            break;
        case SkyUI::MENUACTION_CONTROLLER_VIBRATION:
            if (!Input::ControllerSystemAvailable()) { str = GXTConfig::Get("SK_NOGI"); break; }
            str = SkyUI::prefsVibration ? GXTConfig::Get("FEM_ON") : GXTConfig::Get("FEM_OFF");
            break;
#ifdef GTASA
        case SkyUI::MENUACTION_SKYUI_CONTROLLER_TYPE:
            str = HelpPrompts::controllerPlayStationButtons ? GXTConfig::Get("SK_PS") : GXTConfig::Get("SK_XBOX");
            break;
        case SkyUI::MENUACTION_SKYUI_ASPECT:
            aspectLabel = SkyUI::menuSettings.GetFormattedValue(4);
            str = aspectLabel.c_str();
            break;
#endif
        case SkyUI::MENUACTION_CHANGELANG:
            switch (_this->m_nPrefsLanguage) {
                case 1:
                    str = GXTConfig::Get("FEL_FRE");
                    break;
                case 2:
                    str = GXTConfig::Get("FEL_GER");
                    break;
                case 3:
                    str = GXTConfig::Get("FEL_ITA");
                    break;
                case 4:
                    str = GXTConfig::Get("FEL_SPA");
                    break;
                default:
                    str = GXTConfig::Get("FEL_ENG");
                    break;
            }
            break;
        default:
            out = SkyUI::menuOptionStringCallbacks.Invoke(action);
            if (out) str = out;
            break;
    }

    return str;
}
