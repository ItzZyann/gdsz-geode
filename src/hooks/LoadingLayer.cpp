#include <Geode/Geode.hpp>
#include <Geode/modify/LoadingLayer.hpp>

using namespace geode::prelude;

class $modify(LoadingLayer) {
    bool init(bool pFromRefresh) {
        if (!LoadingLayer::init(pFromRefresh))
            return false;
        
        // load resources hehe
        auto path = Mod::get()->getResourcesDir().string();
        CCFileUtils::get()->addSearchPath(path.c_str());
        
        auto dir = CCDirector::get();
        auto winSize = dir->getWinSize();
        
        // i hope this still allowed
        // if not then can u guys pls
        // add ids in LoadingLayer? Thanks
        auto bgSpr = getChildByType<CCSprite*>(0);
        auto logoSpr = getChildByType<CCSprite*>(1);
        auto rtLogoSpr = getChildByType<CCSprite*>(2);
        
        bgSpr->setVisible(false);
        logoSpr->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 26.0f));
        rtLogoSpr->setPosition(logoSpr->getPosition() + ccp(0.0f, 80.0f));
        
        auto GM = GameManager::get();
        GM->loadBackground(21);
        GM->loadGround(15);
        GM->setUGV("30", true);
        GM->m_clickedEditor = true;
        
        // subzero logo
        auto subZeroLogo = CCSprite::createWithSpriteFrameName("gj_subzeroLogo_001.png");
        subZeroLogo->setPosition(logoSpr->getPosition() + ccp(140.0f, -46.0f));
        addChild(subZeroLogo, 100);
        
        // background
        auto bgSprNew = CCSprite::create(GM->getBGTexture(21));
        bgSprNew->setPosition(bgSpr->getPosition());
        bgSprNew->setAnchorPoint(bgSpr->getAnchorPoint());
        bgSprNew->setScale(bgSpr->getScale());
        bgSprNew->setColor(bgSpr->getColor());
        addChild(bgSprNew, -1);
        
        return true;
    }
    
    const char* getLoadingString() {
        if (m_fromRefresh)
            return "Loading resources";
        
        switch (rand() % 6) {
            case 1:
                return "Listen to the music to help time your jumps";
            case 2:
                return "Back for more are ya?";
            case 3:
                return "Use practice mode to learn the layout of a level";
            case 4:
                return "If at first you don't succeed, try, try again...";
            case 5:
                return "Customize your character's icon and color!";
            default:
                return "Unlock new icons and colors by completing achievements!";
        }
    }
};