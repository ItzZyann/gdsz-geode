#include <Geode/Geode.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/LocalLevelManager.hpp>

using namespace geode::prelude;

// credits to capeling
// for LevelTools code

class $modify(LevelTools) {
    static GJGameLevel* getLevel(int pLevelID, bool pLoadStr) {
        auto level = GJGameLevel::create();
        
        switch (pLevelID) {
            case 4001:
                level->m_levelName = LevelTools::getAudioTitle(37);
                level->m_audioTrack = 37;
                level->m_difficulty = GJDifficulty::Normal;
                level->m_stars = 4;
                level->m_capacityString = "0_277_213_41_0_0_257_86_0_0_633_250_152_0_0_0_209_319_0_158_86_48_63_0_452_0_0_0_0_0_0_0_0_0_128_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0";
                level->m_timestamp = 22533;
                break;
                
            case 4002:
                level->m_levelName = LevelTools::getAudioTitle(38);
                level->m_audioTrack = 38;
                level->m_difficulty = GJDifficulty::Hard;
                level->m_stars = 6;
                level->m_capacityString = "105_305_0_42_0_0_424_74_0_0_108_481_159_0_0_0_0_0_0_0_0_0_158_0_39_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0";
                level->m_timestamp = 23698;
                break;
                
            case 4003:
                level->m_levelName = LevelTools::getAudioTitle(39);
                level->m_audioTrack = 39;
                level->m_difficulty = GJDifficulty::Harder;
                level->m_stars = 8;
                level->m_capacityString = "0_192_136_45_0_0_0_290_0_0_601_229_159_0_0_0_57_0_0_0_0_0_35_0_0_40_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0_0";
                level->m_timestamp = 21909;
                break;
        }
        
        if (!pLoadStr)
            level->m_levelString = LocalLevelManager::get()->getMainLevelString(pLevelID);
        
        level->m_levelID = pLevelID;
        level->m_levelType = GJLevelType::Main;
        
        if (pLevelID != 3001)
            level->m_coins = 3;
    
        return level;
    }
};

// llm
class $modify(LocalLevelManager) {
    std::string getMainLevelString(int pID) {
        if (pID >= 4001 && pID <= 4003) {
            auto file = Mod::get()->getResourcesDir() / fmt::format("{}.txt", pID);
            auto result = utils::file::readString(file);
            
            if (result)
                return result.unwrap();

            log::error("cant load level bro :broken_heart:");
        }
        
        return LocalLevelManager::getMainLevelString(pID);
    }
};