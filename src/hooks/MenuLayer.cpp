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
        logoSpr->setPosition(ccp(winSize.width * 0.5f, dir->getScreenTop() - 50.0f));

        // make the
        // creator button dark
        auto menuBtn = getChildByID("main-menu");
        auto creatorBtn = reinterpret_cast<CCMenuItemSpriteExtra*>(menuBtn->getChildByID("editor-button"));
        
        if (creatorBtn) 
            creatorBtn->setColor(ccc3(0xA6, 0xA6, 0xA6));
        
        // subzero logo
        auto subZeroLogo = CCSprite::createWithSpriteFrameName("gj_subzeroLogo_001.png");
        subZeroLogo->setPosition(logoSpr->getPosition() + CCPoint(120.0f, -44.0f));
        addChild(subZeroLogo, 100);
        
        // alert warning
        // from my breeze
        auto GM = GameManager::get();
        auto alert = FLAlertLayer::create(
            "SAVE INFO",
            "This <cy>mod</c> uses a different save file,"
            " all save data <cl>will be restored</c>"
            " when you turn off the mod. (The save will be named with -Subzero on it.)",
            "OK"
        );
    
        if (!GM->getGameVariable("2001")) {
            alert->m_scene = this;
            alert->m_noElasticity = true;
            alert->show();
        
            GM->setGameVariable("2001", true);
        }
    
        return true;
    }
    
    void onCreator(CCObject* pSender) {
        int backgroundColor = 5;
        auto dialogLines = CCArray::create();
        
        dialogLines->addObject(DialogObject::create(
        	"The Mechanic",
        	"That is only available in the <cl>full</c> version of <cg>Geometry Dash</c>.",
        	37, 1.0f, false, ccWHITE
        ));
    
        DialogLayer* dialog = DialogLayer::createWithObjects(dialogLines, backgroundColor);
        dialog->updateChatPlacement(DialogChatPlacement::Center);
        dialog->animateInRandomSide();
        dialog->addToMainScene();
    }
};