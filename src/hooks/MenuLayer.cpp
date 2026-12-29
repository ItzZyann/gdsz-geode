#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;
  
        auto dir = CCDirector::get();
        auto winSize = dir->getWinSize();
        
        auto logoSpr = getChildByID("main-title");
        auto menuBtn = getChildByID("main-menu");
        
        logoSpr->setPosition(ccp(winSize.width * 0.5f, dir->getScreenTop() - 50.0f));

        // subzero logo
        auto subZeroLogo = CCSprite::createWithSpriteFrameName("gj_subzeroLogo_001.png");
        subZeroLogo->setPosition(logoSpr->getPosition() + CCPoint(120.0f, -44.0f));
        addChild(subZeroLogo, 100);
        
        return true;
    }
};