#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(MobileAutoDecoUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        spr->setScale(0.65f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(MobileAutoDecoUI::onAutoDecoBtn)
        );
        btn->setID("autodeco-button"_spr);

        if (auto menu = this->getChildByID("undo-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onAutoDecoBtn(CCObject*) {
        FLAlertLayer::create("AutoDeco", "Button works!", "OK")->show();
    }
};
