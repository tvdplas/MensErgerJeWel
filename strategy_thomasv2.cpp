
class ThomasStrategyV2 : public Strategy {
public:
	ThomasStrategyV2(int index) {
        strategyIndex = index;
		description = "thomas maar dan beter";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceroll) override {
		int targetMoveIndex  = -1;

		// Check for pawn that may be entered into base, but is threatened by enemy pawn
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type != ReturnToBase) continue;

			int currentBoardPos = moves[i].prevBoardIndex;
			for (int stepsBackward = 1; stepsBackward <= dice_sides; stepsBackward++) {
				int boardIndex = (currentBoardPos - stepsBackward + num_spaces) % num_spaces;
				Player pawn = gamestate.boardState[boardIndex];
				if (pawn != activePlayer)
					return i;
			}
		}

		// Otherwise, check if we can destroy an enemy pawn
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].destroysPawn != None)
				return i;
		}

		// Return to the base anyways
	    for (int i = 0; i < moves.size(); i++) {
		    if (moves[i].type == ReturnToBase)
		    	return i;
	    }

		// Return to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer)
				return i;
		}

		// Move on board, prioritize ones which are threatened
        vector<int> movesToConsider;
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type == MoveInBase) continue;

        	int currentBoardPos = moves[i].prevBoardIndex;
        	for (int stepsBackward = 1; stepsBackward <= dice_sides; stepsBackward++) {
        		int boardIndex = (currentBoardPos - stepsBackward + num_spaces) % num_spaces;
        		Player pawn = gamestate.boardState[boardIndex];
        		if (pawn != activePlayer)
        			movesToConsider.push_back(i);
        	}
        }

		if (movesToConsider.empty()) {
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
				movesToConsider.pb(bestMove);
			}
		}

		// Then prioritize move on the board
		if (movesToConsider.empty()) {
			for (int i = 0; i < moves.size(); i++) {
				if (moves[i].type == MoveInBase) continue;
				movesToConsider.push_back(i);
			}
		}

		// Or in the base if none other possible
        if (movesToConsider.empty()) {
            for (int i = 0; i < moves.size(); i++) {
                movesToConsider.push_back(i);
            }
        }

		uniform_int_distribution<int> strat(0, movesToConsider.size() - 1);
		return movesToConsider[strat(gen)];
	}
};
