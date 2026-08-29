
class JippePlusPlusStrategy : public Strategy {
public:
	JippePlusPlusStrategy(int index) {
        strategyIndex = index;
		description = "jippe's uitstekende strategie verbeterd met extreme boem kwaliteit";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceRoll) override {
		// Prioritize adding a pawn to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
				return i;
			}
		}

        //Plus Plus boem: Prioritize moves that destroy my pawn
        int bestBoemMove = -1;
        int bestBoemDistance = INT_MAX;
        for (int i = 0; i < moves.size(); i++) {
			if (moves[i].destroysPawn == activePlayer) {
				int distance =
					moves[i].prevBoardIndex == -1
						? -1
						: gamestate.distanceFromStart(
							activePlayer,
							moves[i].prevBoardIndex
						);

				if (bestBoemMove == -1 || distance < bestBoemDistance) {
					bestBoemMove = i;
					bestBoemDistance = distance;
				}
			}
		}

        if(bestBoemMove != -1)
            return bestBoemMove;

		// Prioritize not moving
		for (int i = 0; i < moves.size(); ++i)
			if (moves[i].type == NoMove)
				return i;

		// Prioritize moves that destroy an enemy pawn
		// Among those, choose the pawn closest to the start
	/*	int bestDestroyMove = -1;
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
		}*/

		//Move a pawn in home if possible
		for(int i = 0; i < moves.size(); i++)
			if(moves[i].prevHomeBaseIndex != -1 && moves[i].targetHomeBaseIndex != moves[i].prevHomeBaseIndex)
				return i;

		// Prioritize the pawn closest to the start
		int bestMove = -1;
		int bestDistance = INT_MAX;

		for (int i = 0; i < moves.size(); i++) if (moves[i].destroysPawn == -1 && moves[i].prevBoardIndex != -1) {
			int distance = gamestate.distanceFromStart(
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

		//Hit someone else if you must
		for (int i = 0; i < moves.size(); i++) if (moves[i].prevBoardIndex != -1) {
			int distance = gamestate.distanceFromStart(
						activePlayer,
						moves[i].prevBoardIndex
					);

			if (distance < bestDistance) {
				bestMove = i;
				bestDistance = distance;
			}
		}

		return bestMove;

        assert(false);
	}
};
