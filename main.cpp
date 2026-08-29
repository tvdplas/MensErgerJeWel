
#include "./backend.cpp"
#include "./strategy_thomas.cpp"
#include "./strategy_jippe.cpp"
#include "./strategy_mike.cpp"
#include "./strategy_jippe_plus_plus.cpp"
#include "./strategy_kill_mike.cpp"
#include "./strategy_verwoerd.cpp"
#include "./strategy_felix.cpp"

const bool printGame = false;

pair<int, int> run(const vector<Strategy*> &strategies) {
    assert(strategies.size() >= 2 && strategies.size() <= max_players);
    
    GameState gameState(strategies);

    int currentStrategyIndex = 0;
    int numTurns = 0;
    while (gameState.hasWon() == None) {
        numTurns++;

        int diceRoll = dice(gen);
        Player player = strategies[currentStrategyIndex]->activePlayer;
        vector<Move> moves = gameState.availableMoves(player, diceRoll);
        for (Move m : moves) assert(m.executingPlayer == player);

        if (moves.size() != 0) {
            int moveIndex = strategies[currentStrategyIndex]->getMoveIndex(gameState, moves, diceRoll);
            assert(moveIndex >= 0 && moveIndex < moves.size());
            gameState.executeMove(moves[moveIndex]);
        }

        if (diceRoll != dice_sides) {
            currentStrategyIndex = (currentStrategyIndex + 1) % gameState.activePlayerCount;
        }

        if (printGame) {
            for (Player i : gameState.boardState) {
                if (i == -1) cout << "-";
                else cout << i;
            }
            cout << endl;
        }
    }

    Player winningPlayer = gameState.hasWon();
    for (int i = 0; i < strategies.size(); i++) if (strategies[i]->activePlayer == winningPlayer) return {i, numTurns};
    assert(false);
}

const bool outputToCsv = false;
const string csvSeparator = ",";

signed main() {
    vector<Strategy*> strats = { new JippeStrategy(0), new KillMikeStrategy(1,0), new KillMikeStrategy(2, 0), new FelixStrategy(3)};
    vector<int> wins(max_players);
    vector<int> playerWins(max_players);
    int numberOfGames, totalTurns = 0;
    cin >> numberOfGames;
    
    ofstream resFile;
    if (outputToCsv){
        resFile.open("res.csv");
        resFile << "Turns" << csvSeparator << "PlayerWin" << csvSeparator << "StratWin" << endl;
    }
    for (int gameIndex = 0; gameIndex < numberOfGames; gameIndex++) {
       // shuffle(strats.begin(), strats.end(), gen);
        pair<int, int> result = run(strats);
        wins[strats[result.first]->strategyIndex]++;
        playerWins[result.first]++;
        totalTurns += result.second;
        if (outputToCsv) resFile << result.second << csvSeparator << result.first << csvSeparator << strats[result.first]->strategyIndex << endl;
    }
    if (outputToCsv) resFile.close();
    
    cout << "wins: ";
    for (int i = 0; i < max_players; ++i) cout << wins[i] << " ";
    cout << endl << "turns: " << fixed << setprecision(8) << (ld) totalTurns / numberOfGames << endl;
    
    return 0;
}