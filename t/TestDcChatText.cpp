/*
 * mod-dungeon-clear — TestDcChatText.cpp
 */

#include "Ai/Dungeon/DungeonClear/Util/DcChatText.h"

#include "gtest/gtest.h"

using DcChatText::CHINESE;
using DcChatText::FRENCH;
using DcChatText::GERMAN;
using DcChatText::In;

TEST(DcChatText, KeepsNamesAndNumbers)
{
    EXPECT_EQ(In("Skipped Edwin VanCleef. Heading to Cookie.", FRENCH), "Edwin VanCleef est passé. Direction : Cookie.");
    EXPECT_EQ(In("Waiting for Bob, 42 yards away.", GERMAN), "Ich warte auf Bob, 42 Meter entfernt.");
    EXPECT_EQ(In("Dungeon clear paused.", GERMAN), "Dungeon Clear pausiert.");
}

TEST(DcChatText, LeavesTheRestInEnglish)
{
    EXPECT_EQ(In("Dungeon clear paused.", 0), "Dungeon clear paused.");
    EXPECT_EQ(In("Dungeon clear paused.", -1), "Dungeon clear paused.");
    EXPECT_EQ(In("Dungeon clear paused.", 6), "Dungeon clear paused.");
    EXPECT_EQ(In("1. Cookie @ (1, 2, 3) [alive]", FRENCH), "1. Cookie @ (1, 2, 3) [alive]");
    EXPECT_EQ(In("", FRENCH), "");
    EXPECT_EQ(In("Opening the door to .", FRENCH), "Opening the door to .");
}

// The words inside a sentence are translated too: the boss nobody chose yet, the reason of a stall.
TEST(DcChatText, TranslatesWhatItCarries)
{
    EXPECT_EQ(In("Resumed. Heading to the next boss.", FRENCH), "On repart. Direction : le prochain boss.");
    EXPECT_EQ(In("Dungeon clear: on. Next boss: none. Skipped: 0. Stalled: Opening the door to Cookie.", GERMAN),
              "Dungeon Clear: an. Nächster Boss: keiner. Übersprungen: 0. Blockiert: Ich öffne die Tür zu Cookie.");
}

// The Dungeon Finder's notice, with the reason inside.
TEST(DcChatText, SpeaksForTheDungeonFinder)
{
    EXPECT_EQ(In("|cffff8000[Dungeon Finder]|r Could not fill your group this time (no group proposal in 120 s) "
                 "\xe2\x80\x94 you are still queued normally.", FRENCH),
              "|cffff8000[Recherche de donjon]|r Impossible de compl\xc3\xa9ter ton groupe cette fois (aucune "
              "proposition de groupe en 120 s). Tu restes dans la file normale.");
}

// A Chinese client reads the same lines in Simplified Chinese, the numbers and names kept as they are.
TEST(DcChatText, SpeaksChinese)
{
    EXPECT_EQ(In("Dungeon clear paused.", CHINESE), "副本清扫已暂停。");
    EXPECT_EQ(In("Waiting for Bob, 42 yards away.", CHINESE), "正在等 Bob，还有 42 码。");
    EXPECT_EQ(In("|cffff8000[Dungeon Finder]|r Could not fill your group this time (no group proposal in 120 s) "
                 "\xe2\x80\x94 you are still queued normally.", CHINESE),
              "|cffff8000[地下城查找器]|r 这次没能填满你的队伍（120 秒内没有队伍提案） —— 你仍排在正常队列中。");
    EXPECT_EQ(In("Thrall (from your guild) joined your group and keeps its own level and gear.", CHINESE),
              "Thrall（来自你的公会）加入了你的队伍，将保持自己的等级和装备。");
    EXPECT_EQ(In("Jaina (from <Kirin Tor>) joined your group and keeps its own level and gear.", CHINESE),
              "Jaina（来自 <Kirin Tor>）加入了你的队伍，将保持自己的等级和装备。");
}

// Every line has as many gaps in each language, and is reached: no line before it takes its text.
TEST(DcChatText, EveryLineIsReached)
{
    auto const gaps = [](std::string_view text)
    {
        int count = 0;
        for (std::size_t at = text.find("{}"); at != std::string_view::npos; at = text.find("{}", at + 2))
            ++count;
        return count;
    };
    auto const fill = [](std::string text)
    {
        for (std::size_t at = text.find("{}"); at != std::string::npos; at = text.find("{}"))
            text.replace(at, 2, "Xyz");
        return text;
    };
    for (DcChatText::Line const& line : DcChatText::LINES)
    {
        EXPECT_EQ(gaps(line.english), gaps(line.french)) << line.english;
        EXPECT_EQ(gaps(line.english), gaps(line.german)) << line.english;
        EXPECT_EQ(gaps(line.english), gaps(line.chinese)) << line.english;
        EXPECT_FALSE(line.chinese.empty()) << line.english;
        EXPECT_EQ(In(fill(std::string(line.english)), FRENCH), fill(std::string(line.french))) << line.english;
        EXPECT_EQ(In(fill(std::string(line.english)), GERMAN), fill(std::string(line.german))) << line.english;
        EXPECT_EQ(In(fill(std::string(line.english)), CHINESE), fill(std::string(line.chinese))) << line.english;
    }
}
