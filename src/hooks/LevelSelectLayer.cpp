#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>

using namespace geode::prelude;

// credits to capeling
// for the code

class $modify(LevelSelectLayer) {
    bool init(int pPageID) {
        if (pPageID >= 4000 && pPageID <= 4002)
            pPageID -= 4000;
        else if (pPageID < 0 || pPageID > 2)
            pPageID = 0;

        if (!LevelSelectLayer::init(pPageID))
            return false;

        m_scrollLayer->m_dynamicObjects->removeAllObjects();

        for (auto dot : CCArrayExt<CCSprite*>(m_scrollLayer->m_dots)) {
            dot->removeFromParent();
        }

        m_scrollLayer->m_dots->removeAllObjects();

        for (int id = 4001; id <= 4003; id++) {
            m_scrollLayer->m_dynamicObjects->addObject(GameLevelManager::get()->getMainLevel(id, true));
        }

        auto comingSoon = GJGameLevel::create();
        comingSoon->m_levelID = -1;
        m_scrollLayer->m_dynamicObjects->addObject(comingSoon);

        auto batchNode = CCSpriteBatchNode::create("smallDot.png", 4);
        m_scrollLayer->addChild(batchNode, 5);

        for (int i = 0; i < m_scrollLayer->m_dynamicObjects->count(); i++) {
            auto sprite = CCSprite::create("smallDot.png");
            batchNode->addChild(sprite);
            m_scrollLayer->m_dots->addObject(sprite);
        }

        m_scrollLayer->updateDots(0.f);
        m_scrollLayer->updatePages();
        updatePageWithObject(
            m_scrollLayer->m_pages->objectAtIndex(pPageID % 3),
            m_scrollLayer->m_dynamicObjects->objectAtIndex(pPageID)
        );

        m_scrollLayer->repositionPagesLooped();

        return true;
    }
    
    ccColor3B colorForPage(int pPageID) {
        switch (pPageID) {
            case 0:
                return GameManager::get()->colorForIdx(5);
            case 1:
                return GameManager::get()->colorForIdx(7);
            case 2:
                return GameManager::get()->colorForIdx(8);
            case 3:
                return GameManager::get()->colorForIdx(9);
            case 4:
                return GameManager::get()->colorForIdx(10);
            case 5:
                return GameManager::get()->colorForIdx(11);
            case 6:
                return GameManager::get()->colorForIdx(1);
            case 7:
                return GameManager::get()->colorForIdx(3);
            case 8:
                return GameManager::get()->colorForIdx(4);
            default:
                return colorForPage(pPageID % 9);
        }
    }
};