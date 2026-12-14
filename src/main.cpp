#include "main.h"

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (!onOpenRandom) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> distr(0, default_splashes.size() - 1);
            splashIndex = distr(gen);
            onOpenRandom = true;
        }

        auto winSize = CCDirector::get()->getWinSize();
        auto splash = CCLabelBMFont::create(default_splashes[splashIndex][0].c_str(), "goldFont.fnt");
        splash->setScale(std::stof(default_splashes[splashIndex][1]));

        if (auto title = this->getChildByID("main-title")) {
            splash->setPosition({
                title->getPositionX() + (title->getContentSize().width * title->getScaleX()) * 0.42f,
                title->getPositionY() - (title->getContentSize().height * title->getScaleY()) * 0.35f
            });
            splash->setRotation(-15.f);
        } else {
            splash->setPosition({winSize.width / 2.f + 130.f, winSize.height / 2.f + 45.f});
            splash->setRotation(-15.f);
        }

        auto scaleUp = CCScaleTo::create(0.3f, splash->getScale() * 1.08f);
        auto scaleDown = CCScaleTo::create(0.3f, splash->getScale());
        splash->runAction(CCRepeatForever::create(CCSequence::create(scaleUp, scaleDown, nullptr)));

        splash->setZOrder(15);
        splash->setID("minecraft-splash");
        this->addChild(splash);

        return true;
    }
};

class $modify(MyPauseLayer, PauseLayer) {
    void onQuit(CCObject* sender) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(0, default_splashes.size() - 1);
        splashIndex = distr(gen);
        PauseLayer::onQuit(sender);
    }
};
