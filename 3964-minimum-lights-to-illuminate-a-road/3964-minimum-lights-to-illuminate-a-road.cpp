class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left] += 1;
                diff[right + 1] -= 1;
            }
        }
        
        int added_bulbs = 0;
        int active_lights = 0;
        int covered_until = -1;
        
        for (int i = 0; i < n; ++i) {
            active_lights += diff[i];
            
            if (active_lights == 0 && i > covered_until) {
                added_bulbs++;
                covered_until = i + 2;
            }
        }
        
        return added_bulbs;
    }
};

