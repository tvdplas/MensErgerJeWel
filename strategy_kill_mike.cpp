
class KillMikeStrategy : public Strategy {
    int mike;
public:
	KillMikeStrategy(int index, int target) {
        strategyIndex = index;
		description = "jippe's uitstekende strategie";
        mike = target;
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceRoll) override {
        // Prioritize killing Mike
        for(int i = 0; i < moves.size(); i++)
            if(moves[i].destroysPawn == mike)
                return i;

		// Determine if you can spawn
		bool canspawn = false;
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
				canspawn = true;
			}
		}

		// Move closer to Mike
        int part = gamestate.boardState.size() / gamestate.playerPawnsInStock.size();
		int bestmove = -1, bestmikedist = INT_MAX;
        vi nextmikes(moves.size(), -1);
		for (int i = 0; i < moves.size(); i++){
			if(moves[i].type == MoveOnBoard && moves[i].destroysPawn == -1){
                ll nextmike = moves[i].prevBoardIndex;
                while(true){
                    nextmike++;
                    if(nextmike == part * (strategyIndex + 1)){
 						nextmike = -1; break;
					}
                    if(nextmike == gamestate.boardState.size()) nextmike = 0;
                    if(gamestate.boardState[nextmike] == mike) break;
                }
				int mikedist = -1;
				if(nextmike != -1)
				{
					mikedist = (nextmike - moves[i].prevBoardIndex + gamestate.boardState.size()) % gamestate.boardState.size();
					if(mikedist < bestmikedist && mikedist > diceRoll){
						bestmikedist = mikedist;
						bestmove = i;
					}
				}
				nextmikes[i] = mikedist;
			}
		}
		if(bestmove != -1 && (bestmikedist - diceRoll <= 6 || !canspawn))
        	return bestmove;

		// Prioritize adding a pawn to the board
		for (int i = 0; i < moves.size(); i++) {
			if (moves[i].type == AddToBoard && moves[i].destroysPawn != activePlayer) {
				return i;
			}
		}

        // Move closest to mikes starting point
        for(int i = 0; i < moves.size(); i++)
        	if(moves[i].type == MoveOnBoard && nextmikes[i] == -1 && moves[i].destroysPawn == -1 && nextmikes[i] > diceRoll) {
				int distmike = (mike * part + gamestate.boardState.size() - moves[i].targetBoardIndex) % gamestate.boardState.size();
				int distend = ((strategyIndex + 1) * part - 1 + gamestate.boardState.size() - moves[i].targetBoardIndex) % gamestate.boardState.size();
				if(distmike < distend && bestmikedist > distmike){
					bestmikedist = distmike;
					bestmove = i;
				}
		}
		if(bestmove != -1) return bestmove;

        // Move a pawn in home
        for(int i = 0; i < moves.size(); i++)
            if(moves[i].destroysPawn == -1 && moves[i].type == MoveInBase)
              	return i;

        // Move a pawn forward if you have to
		int maxdist = -1;
        for(int i = 0; i < moves.size(); i++)
            if(moves[i].destroysPawn == -1) {
            	int distance = gamestate.distanceFromStart(
					activePlayer,
					moves[i].prevBoardIndex
				);
            	if(distance > maxdist) {
            		maxdist = distance;
            		bestmove = i;
            	}
            }
		if(bestmove != -1)
			return bestmove;

        // Destroy yourself if you can
        for(int i = 0; i < moves.size(); i++)
            if(moves[i].destroysPawn == strategyIndex) {
            	int distance = gamestate.distanceFromStart(
					activePlayer,
					moves[i].prevBoardIndex
				);
            	if(distance > maxdist) {
            		maxdist = distance;
            		bestmove = i;
            	}
            }
		if(bestmove != -1)
			return bestmove;

        //Destroy someone else if you have to
		for(int i = 0; i < moves.size(); i++){
				int distance = gamestate.distanceFromStart(
					activePlayer,
					moves[i].prevBoardIndex
				);
				if(distance > maxdist) {
					maxdist = distance;
					bestmove = i;
				}
			}
        return 0;

        assert(false);
	}
};
