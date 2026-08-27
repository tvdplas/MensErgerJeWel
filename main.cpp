
#include "./backend.cpp"
#include "./strategy_thomasv2.cpp"
#include "./strategy_jippe.cpp"
#include "./strategy_mike.cpp"

bool print = false;

pair<int, int> run(const vector<Strategy*> &strategies) {
    assert(strategies.size() >= 2 && strategies.size() <= 4);
    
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

		if (print) {
			for (auto i : gameState.boardState) {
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

signed main() {
    vector<Strategy*> strats = {new MikeStrategy(0), new MikeStrategy(1), new ThomasStrategyV2(2), new ThomasStrategyV2(3)};
    
    vector<int> wins(4);
    vector<int> playerWins(4);
    int numberOfGames, totalTurns = 0;
    cin >> numberOfGames;

	ofstream resFile;
	resFile.open("res.csv");

	resFile << "Turns,PlayerWin,StratWin" << endl;
	for (int gameIndex = 0; gameIndex < numberOfGames; gameIndex++) {
        shuffle(strats.begin(), strats.end(), gen);
        pair<int, int> result = run(strats);
        wins[strats[result.first]->strategyIndex]++;
        playerWins[result.first]++;
        totalTurns += result.second;

		resFile << result.second << "," << result.first <<  "," << strats[result.first]->strategyIndex << endl;
    }

	resFile.close();

    cout << "wins: ";
    for (int i = 0; i < 4; ++i) cout << wins[i] << " ";
    cout << endl << "turns: " << fixed << setprecision(8) << (ld) totalTurns / numberOfGames << endl;
	return 0;
}