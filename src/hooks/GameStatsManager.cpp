#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>

using namespace geode::prelude;

class $modify(GameStatsManager) {
    void checkCoinAchievement(GJGameLevel* level) {
        GameStatsManager::checkCoinAchievement(level);

        int id = level->m_levelID.value();
        if (level->m_levelType != GJLevelType::Main || id < 4001 || id > 4003)
            return;

        int collected = 0;
        for (int i = 1; i <= 3; i++) {
            if (hasSecretCoin(level->getCoinKey(i)))
                collected++;
        }

        auto achievement = fmt::format("geometry.ach.subzero.coins{:03}", id - 4000);
        GameManager::get()->reportAchievementWithID(achievement.c_str(), collected * 100 / 3, false);
    }
};