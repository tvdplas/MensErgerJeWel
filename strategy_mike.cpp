
class MikeStrategy : public Strategy {
public:
	MikeStrategy(int index) {
        strategyIndex = index;
		description = "simpel maar effectief";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceroll) override {
		// 1. Prioritize adding a pawn to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard) {
				return i;
			}
		}

		// 2. Prioritize moves that destroy a pawn.
		// Among those, choose the pawn furthest from the start.
		int bestDestroyMove = -1;
		int bestDestroyDistance = -1;

		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].destroysPawn != None) {
				int distance =
					moves[i].prevBoardIndex == -1
						? -1
						: gamestate.distanceFromStart(
							activePlayer,
							moves[i].prevBoardIndex
						);

				if (distance > bestDestroyDistance) {
					bestDestroyMove = i;
					bestDestroyDistance = distance;
				}
			}
		}

		if (bestDestroyMove != -1) {
			return bestDestroyMove;
		}
        
        // 3. Prioritize making way for adding pawns to the board if there are still pawns in stock
        int myStartIndex = gamestate.startIndex(activePlayer);
        if (gamestate.playerPawnsInStock[activePlayer] >= 1 && gamestate.boardState[myStartIndex] == activePlayer) {
            for (int i = 0; i < moves.size(); i++) {
                if (moves[i].prevBoardIndex == myStartIndex) {
                    return i;
                }
            }
        }
        
		// 4. Prioritize moving furthest pawn
		int bestMove = -1;
		int bestDistance = -2;

		for (int i = 0; i < moves.size(); i++) {
			int distance =
				moves[i].prevBoardIndex == -1
					? -1
					: gamestate.distanceFromStart(
						activePlayer,
						moves[i].prevBoardIndex
					);

			if (distance > bestDistance) {
				bestMove = i;
				bestDistance = distance;
			}
		}
        
        if (bestMove != -1) {
            return bestMove;
        }
        
        // 5. Pick random base move
        
		uniform_int_distribution<int> strat(0, moves.size() - 1);
		return strat(gen);
	}
};
