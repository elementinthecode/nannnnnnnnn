#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/utils/async.hpp>

using namespace geode::prelude;

class $modify(NaNPauseLayer, PauseLayer) {
	struct Fields {
		CCNode* overlay = nullptr;
	};

	void customSetup() {
		PauseLayer::customSetup();

		auto spr = ButtonSprite::create("NaN");
		auto btn = CCMenuItemSpriteExtra::create(
			spr, this, menu_selector(NaNPauseLayer::onNaN)
		);

		auto menu = CCMenu::create();
		menu->addChild(btn);

		auto winSize = CCDirector::get()->getWinSize();
		menu->setPosition({ winSize.width - 50.f, 40.f });
		this->addChild(menu);
	}

	void onNaN(CCObject*) {
		auto fields = m_fields.self();

		// toggle off
		if (fields->overlay) {
			fields->overlay->removeFromParent();
			fields->overlay = nullptr;
			return;
		}

		// no video chosen yet: ask for one
		auto path = Mod::get()->getSettingValue<asp::fs::Path>("video-path");
		std::string pathStr = std::string(path.string());
		if (pathStr.empty()) {
			async::spawn(
				file::pick(file::PickMode::OpenFile, {}),
				[](Result<std::optional<asp::fs::Path>> result) {
					if (result.isOk()) {
						auto picked = result.unwrap();
						if (picked) {
							Mod::get()->setSettingValue<asp::fs::Path>("video-path", *picked);
						}
					}
				}
			);
			return;
		}

		// video chosen: show overlay (placeholder until playback is added)
		auto winSize = CCDirector::get()->getWinSize();
		auto overlay = CCLayerColor::create({ 0, 0, 0, 200 }, winSize.width, winSize.height);
		overlay->setZOrder(100);

		auto slash = pathStr.find_last_of("/\\");
		std::string name = slash == std::string::npos ? pathStr : pathStr.substr(slash + 1);
		auto label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
		label->setScale(0.6f);
		label->setPosition({ winSize.width / 2, winSize.height / 2 });
		overlay->addChild(label);

		this->addChild(overlay);
		fields->overlay = overlay;
	}
};
