
class ThomasStrategyV2 : public Strategy {
public:
	ThomasStrategyV2(int index) {
        strategyIndex = index;
		description = "willekeurige zet niet in je honk";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves, const int diceroll) override {
        vector<int> movesToConsider;
        for (int i = 0; i < moves.size(); i++) {
            if (moves[i].type != MoveInBase) {
                movesToConsider.push_back(i);
            }
        }
        if (movesToConsider.empty()) {
            for (int i = 0; i < moves.size(); i++) {
                movesToConsider.push_back(i);
            }
        }
		uniform_int_distribution<int> strat(0, movesToConsider.size() - 1);
		return movesToConsider[strat(gen)];
	}
};

class ThomasStrategyOld : public Strategy {
public:
	ThomasStrategyOld(int index) {
        strategyIndex = index;
		description = "willekeurige zet uit lijst";
	};

public:
	int getMoveIndex(const GameState &gamestate, const vector<Move> &moves) override {
		uniform_int_distribution<int> strat(0, moves.size() - 1);
		return strat(gen);
	}
};
