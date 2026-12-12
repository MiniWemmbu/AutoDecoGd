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
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("AutoDeco", "Select layout blocks first!", "OK")->show();
            return;
        }

        auto editor = LevelEditorLayer::get();
        auto created = CCArray::create();

        for (auto* obj : CCArrayExt<GameObject*>(selected)) {
            CCPoint pos = obj->getPosition();

            if (auto* fill = editor->createObject(211, pos, false)) {
                fill->m_baseColorID = 1;
                fill->m_zOrder = -2;
                created->addObject(fill);
            }

            if (auto* detail = editor->createObject(1764, pos + ccp(0.f, 7.5f), false)) {
                detail->m_baseColorID = 2;
                detail->m_zOrder = 2;
                created->addObject(detail);
            }
        }

        if (created->count() > 0) {
            this->selectObjects(created, true);
            this->updateButtons();
        }
    }
};
