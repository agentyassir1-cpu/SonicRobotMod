#include <Geode/modify/PlayerObject.hpp>
#include <Geode/loader/SettingV3.hpp>

using namespace geode::prelude;

static int maxFrames = 4;
auto chosenGameSprite = Mod::get()->getSettingValue<std::string>("selected-sprite");
auto disableInClassic = Mod::get()->getSettingValue<bool>("disable-inclassic");
auto isCompatDisabled = Mod::get()->getSettingValue<bool>("disable-compat");
auto dynamicToggle = Mod::get()->getSettingValue<bool>("dynamic-toggle");
auto dynamicFrames = Mod::get()->getSettingValue<bool>("dynamic-frames");
auto isModEnabled = Mod::get()->getSettingValue<bool>("enable-sonicmod");
auto enableSounds = Mod::get()->getSettingValue<bool>("enable-sfx");
auto globalSounds = Mod::get()->getSettingValue<bool>("global-sfx");
auto sonicBall = Mod::get()->getSettingValue<bool>("sonic-ball");
auto sonicCube = Mod::get()->getSettingValue<bool>("sonic-cube");
auto doIdleAnim = false;

// Individual SFX settings
auto selectedJumpSound = Mod::get()->getSettingValue<std::string>("jump-sfx");
auto cubeJumpSFX = Mod::get()->getSettingValue<std::string>("cubejump-sfx");
auto selectedOrbSound = Mod::get()->getSettingValue<std::string>("orb-sfx");
auto selectedDashStartSound = Mod::get()->getSettingValue<std::string>("dash-start-sfx");
auto selectedDashStopSound = Mod::get()->getSettingValue<std::string>("dash-stop-sfx");
auto selectedPadSound = Mod::get()->getSettingValue<std::string>("pad-sfx");

$on_mod(Loaded) {
    listenForSettingChanges<std::string>("selected-sprite", [](std::string value) {
        chosenGameSprite = value;
    });
    listenForSettingChanges<bool>("disable-compat", [](bool value) {
        isCompatDisabled = value;
    });
    listenForSettingChanges<bool>("enable-sonicmod", [](bool value) {
        isModEnabled = value;
    });
    listenForSettingChanges<bool>("enable-sfx", [](bool value) {
        enableSounds = value;
    });
    listenForSettingChanges<bool>("global-sfx", [](bool value) {
        globalSounds = value;
    });
    listenForSettingChanges<bool>("dynamic-toggle", [](bool value) {
        dynamicToggle = value;
    });
    listenForSettingChanges<bool>("dynamic-frames", [](bool value) {
        dynamicFrames = value;
    });
    // Individual SFX settings
    listenForSettingChanges<std::string>("jump-sfx", [](std::string value) {
        selectedJumpSound = value;
    });
    listenForSettingChanges<std::string>("orb-sfx", [](std::string value) {
        selectedOrbSound = value;
    });
    listenForSettingChanges<std::string>("dash-start-sfx", [](std::string value) {
        selectedDashStartSound = value;
    });
    listenForSettingChanges<std::string>("dash-stop-sfx", [](std::string value) {
        selectedDashStopSound = value;
    });
    listenForSettingChanges<std::string>("pad-sfx", [](std::string value) {
        selectedPadSound = value;
    });
    listenForSettingChanges<bool>("disable-inclassic", [](bool value) {
        disableInClassic = value;
    });
    // extra settings
    listenForSettingChanges<bool>("sonic-ball", [](bool value) {
        sonicBall = value;
    });
    listenForSettingChanges<bool>("sonic-cube", [](bool value) {
        sonicCube = value;
    });
    listenForSettingChanges<std::string>("cubejump-sfx", [](std::string value) {
        cubeJumpSFX = value;
    });
}

class $modify(PlayerObject) {
    struct Fields {
        float m_animationTimer = 0.f;
        float m_bumpTimer = 0.f; 
        int m_maxFrames = 4; 
        int m_currentFrame = 1; 
        bool m_flippedX = false; 
        bool m_flippedY = false; 
        bool
