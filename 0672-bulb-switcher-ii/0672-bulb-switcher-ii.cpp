class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 3);
        unordered_set<int> states;
        states.insert(0);
        int all = (1 << n) - 1;
        vector<int> masks = {
            all,
            0b010,
            0b101,
            0b001
        };
        for (int i = 0; i < presses; i++) {
            unordered_set<int> nextStates;
            for (int state : states) {
                for (int mask : masks) {
                    nextStates.insert(state ^ (mask & all));
                }
            }
            states = nextStates;
        }
        return states.size();
    }
};
