
class JippeStrategy : public Strategy {
public:
	JippeStrategy(int index) {
        strategyIndex = index;
		description = "jippe's uitstekende strategie";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceRoll) override {
		// Prioritize adding a pawn to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
				return i;
			}
		}

		// Prioritize moves that destroy an enemy pawn
		// Among those, choose the pawn closest to the start
		int bestDestroyMove = -1;
		int bestDestroyDistance = INT_MAX;

		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].destroysPawn != None && moves[i].destroysPawn != activePlayer) {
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

		// Prioritize the pawn closest to the start
		int bestMove = -1;
		int bestDistance = INT_MAX;

		for (int i = 0; i < moves.size(); i++) if (moves[i].destroysPawn != activePlayer) {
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
        
        // Prioritize not moving
        for (int i = 0; i < moves.size(); ++i)
            if (moves[i].type == NoMove)
                return i;
        
        assert(false);
	}
};
