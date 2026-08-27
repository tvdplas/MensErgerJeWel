
class JippeStrategy : public Strategy {
public:
	JippeStrategy(int index) {
        strategyIndex = index;
		description = "jippe's uitstekende strategie";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceRoll) override {
		// 1. Prioritize adding a pawn to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard) {
				return i;
			}
		}

		// 2. Prioritize moves that destroy a pawn.
		// Among those, choose the pawn closest to the start.
		int bestDestroyMove = -1;
		int bestDestroyDistance = INT_MAX;

		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].destroysPawn != None) {
				int distance =
					moves[i].prevBoardIndex == -1
						? -1
						: gamestate.distanceFromStart(
							activePlayer,
							moves[i].prevBoardIndex
						);

				if (bestDestroyMove == -1 || distance < bestDestroyDistance) {
					bestDestroyMove = i;
					bestDestroyDistance = distance;
				}
			}
		}

		if (bestDestroyMove != -1) {
			return bestDestroyMove;
		}

		// 3. Prioritize the pawn closest to the start
		int bestMove = -1;
		int bestDistance = INT_MAX;

		for (int i = 0; i < moves.size(); i++) {
			int distance =
				moves[i].prevBoardIndex == -1
					? INT_MAX
					: gamestate.distanceFromStart(
						activePlayer,
						moves[i].prevBoardIndex
					);

			if (distance < bestDistance) {
				bestMove = i;
				bestDistance = distance;
			}
		}

        if (bestMove != -1) {
            return bestMove;
        }
        
        // 4. Pick random base move
        
		uniform_int_distribution<int> strat(0, moves.size() - 1);
		return strat(gen);
	}
};
