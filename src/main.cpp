#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/FLAlertLayer.hpp>

using namespace geode::prelude;

class $modify(MobileAutoDecoUI, EditorUI) {
	bool init(LevelEditorLayer* editorLayer) {
		if (!EditorUI::init(editorLayer)) {
			return false;
		}

		auto spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
		if (!spr) {
			spr = CCSprite::create("GJ_button_01.png");
		}
		if (spr) {
			spr->setScale(0.65f);
			auto btn = CCMenuItemSpriteExtra::create(
				spr,
				this,
				menu_selector(MobileAutoDecoUI::onAutoDecoBtn)
			);
			btn->setID("autodeco-button");

			if (auto menu = this->getChildByID("toolbar-categories-menu")) {
				menu->addChild(btn);
				menu->updateLayout();
			}
		}

		return true;
	}

	void onAutoDecoBtn(CCObject*) {
		FLAlertLayer::create("AutoDeco", "AutoDeco button pressed!", "OK")->show();
	}
};
