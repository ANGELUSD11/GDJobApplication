#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "JobApplication.hpp"

using namespace geode::prelude;

class $modify(JobApplicationMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        CCSprite* sprite = CircleButtonSprite::createWithSprite(
            "briefcase.png"_spr, 1.f, CircleBaseColor::Green, CircleBaseSize::MediumAlt
        );
        if (!sprite || sprite->isUsingFallback()) {
            sprite = ButtonSprite::create("JOB");
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(JobApplicationMenuLayer::onJobApplication)
        );
        button->setID("job-application-button"_spr);

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(button);
            menu->updateLayout();
        }
        else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("job-application-menu"_spr);
            fallbackMenu->addChild(button);
            fallbackMenu->setPosition({winSize.width - 30.f, 30.f});
            this->addChild(fallbackMenu);
        }

        return true;
    }

    void onJobApplication(CCObject*) {
        if (auto popup = job_application::ApplicationPopup::create()) {
            popup->show();
        }
    }
};
