#include <rhatt/ui/nodes/KofiSetting.hpp>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cw;

Result<std::shared_ptr<SettingV3>> KofiSettingV3::parse(std::string key, std::string modID, matjson::Value const& json) {
    auto res = std::make_shared<KofiSettingV3>();
    auto root = checkJson(json, "KofiSettingV3");

    res->init(std::move(key), std::move(modID), root);
    res->parseNameAndDescription(root);
    res->parseEnableIf(root);

    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

bool KofiSettingV3::load(matjson::Value const&) {
    return true;
}

bool KofiSettingV3::save(matjson::Value&) const {
    return true;
}

bool KofiSettingV3::isDefaultValue() const noexcept {
    return true;
}

void KofiSettingV3::reset() {}

SettingNodeV3* KofiSettingV3::createNode(float width) {
    return KofiSettingNodeV3::create(std::static_pointer_cast<KofiSettingV3>(shared_from_this()), width);
}

bool KofiSettingNodeV3::init(std::shared_ptr<KofiSettingV3> setting, float width) {
    if (!SettingNodeV3::init(setting, width)) return false;

    auto btn = Button::createWithNode(
        ButtonBackgroundSprite::createWithNodeLabel(
            CCSprite::createWithSpriteFrameName("GJ_bigDiamond_001.png"),
            "Support me on Ko-fi!",
            cw::font::gold,
            "GJ_button_03.png"
        ),
        [](auto) {
            web::openLinkInBrowser("https://cwrk.cc/kofi");
        }
    );
    btn->setID("support-me-btn");
    btn->setScale(0.375f);

    addChildAtPosition(btn, Anchor::Center, {}, false);

    auto wiggly = WebSprite::create({ 50.0f, 50.0f }, false);
    wiggly->setID("little-guy");

    wiggly->load(
        "https://cdn.discordapp.com/emojis/1566226959132917840.webp?size=256&animated=true",
        [wiggly](WebSprite::LoadResult res) {
            if (res.isErr()) return wiggly->removeFromParent();

            wiggly->rescaleContainer();
            wiggly->runAction(
                CCEaseExponentialOut::create(
                    CCMoveTo::create(
                        0.375f,
                        { wiggly->getPositionX(), 1.25f }
                    )
                )
            );
        }
    );

    addChildAtPosition(wiggly, Anchor::BottomLeft, { 50.0f, -(wiggly->getScaledContentHeight()) }, false);

    updateState(nullptr);

    return true;
}

void KofiSettingNodeV3::updateState(CCNode* invoker) {
    SettingNodeV3::updateState(invoker);
}

void KofiSettingNodeV3::onCommit() {}
void KofiSettingNodeV3::onResetToDefault() {}

KofiSettingNodeV3* KofiSettingNodeV3::create(std::shared_ptr<KofiSettingV3> setting, float width) {
    auto ret = new KofiSettingNodeV3();
    if (ret->init(setting, width)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}

bool KofiSettingNodeV3::hasUncommittedChanges() const noexcept {
    return false;
}

bool KofiSettingNodeV3::hasNonDefaultValue() const noexcept {
    return false;
}

std::shared_ptr<KofiSettingV3> KofiSettingNodeV3::getSetting() const noexcept {
    return std::static_pointer_cast<KofiSettingV3>(SettingNodeV3::getSetting());
}

$on_game(Loaded) {
    (void)Mod::get()->registerCustomSettingType("kofi", &KofiSettingV3::parse);
}