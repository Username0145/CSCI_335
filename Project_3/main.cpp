#include <iostream>
#include <vector>
#include <string>
#include "PlayerStream.hpp"  // adjust include paths to match your project
#include "Player.hpp"
#include "Leaderboard.hpp"

// helper to print a RankingResult nicely
void printResult(const std::string& label, const RankingResult& result) {
    std::cout << "=== " << label << " ===" << std::endl;

    // print top_ players
    std::cout << "top_ (" << result.top_.size() << " players):" << std::endl;
    for (const Player& p : result.top_) {
        std::cout << "  " << p.name_ << " — level " << p.level_ << std::endl;
    }

    // print cutoffs_ if any
    if (!result.cutoffs_.empty()) {
        std::cout << "cutoffs_:" << std::endl;
        for (const auto& pair : result.cutoffs_) {
            std::cout << "  after " << pair.first << " players → min level " << pair.second << std::endl;
        }
    } else {
        std::cout << "cutoffs_: empty (offline algorithm)" << std::endl;
    }

    std::cout << "elapsed_: " << result.elapsed_ << " ms" << std::endl;
    std::cout << std::endl;
}

int main() {
    // sample players
    std::vector<Player> players = {
        Player("ALICE",   120),
        Player("BOB",     450),
        Player("CAROL",   890),
        Player("DAVE",    230),
        Player("EVE",     670),
        Player("FRANK",   310),
        Player("GRACE",   980),
        Player("HANK",    150),
        Player("IVY",     760),
        Player("JACK",    540),
        Player("KAREN",   820),
        Player("LEO",     390),
        Player("MONA",    710),
        Player("NICK",    260),
        Player("OLIVIA",  930),
        Player("PAUL",    480),
        Player("QUINN",   610),
        Player("ROSE",    340),
        Player("SAM",     870),
        Player("TINA",    190)
    };
    // 20 players → top 10% = 2 players

    std::cout << "Total players: " << players.size() << std::endl;
    std::cout << "Top 10% = " << players.size() / 10 << " players" << std::endl;
    std::cout << std::endl;

    // -------------------------------------------------------
    // Test 1: heapRank
    // -------------------------------------------------------
    std::vector<Player> heapPlayers = players;  // copy so we don't modify original
    RankingResult heapResult = Offline::heapRank(heapPlayers);
    printResult("heapRank", heapResult);

    // -------------------------------------------------------
    // Test 2: quickSelectRank
    // -------------------------------------------------------
    std::vector<Player> quickPlayers = players;  // fresh copy
    RankingResult quickResult = Offline::quickSelectRank(quickPlayers);
    printResult("quickSelectRank", quickResult);

    // -------------------------------------------------------
    // Test 3: VectorPlayerStream — check remaining() and nextPlayer()
    // -------------------------------------------------------
    std::cout << "=== VectorPlayerStream ===" << std::endl;
    VectorPlayerStream stream(players);
    std::cout << "remaining() before reading: " << stream.remaining() << std::endl;
    Player first = stream.nextPlayer();
    std::cout << "nextPlayer() → " << first.name_ << " level " << first.level_ << std::endl;
    Player second = stream.nextPlayer();
    std::cout << "nextPlayer() → " << second.name_ << " level " << second.level_ << std::endl;
    std::cout << "remaining() after 2 reads: " << stream.remaining() << std::endl;
    std::cout << std::endl;

    // -------------------------------------------------------
    // Test 4: rankIncoming with reporting interval of 5
    // -------------------------------------------------------
    VectorPlayerStream stream2(players);
    RankingResult onlineResult = Online::rankIncoming(stream2, 5);
    printResult("rankIncoming (interval=5)", onlineResult);

    // -------------------------------------------------------
    // Test 5: runtime_error when stream is exhausted
    // -------------------------------------------------------
    std::cout << "=== Testing runtime_error ===" << std::endl;
    std::vector<Player> tiny = { Player("ONLY", 100) };
    VectorPlayerStream tinyStream(tiny);
    tinyStream.nextPlayer();  // reads the one player
    try {
        tinyStream.nextPlayer();  // should throw
        std::cout << "ERROR — should have thrown!" << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << "Correctly threw runtime_error: " << e.what() << std::endl;
    }
    std::cout << std::endl;

    return 0;
}