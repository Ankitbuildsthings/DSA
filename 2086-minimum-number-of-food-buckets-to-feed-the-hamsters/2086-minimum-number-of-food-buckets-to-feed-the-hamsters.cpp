
class Solution {
public:
    int minimumBuckets(string hamsters) {
        
        int n = hamsters.size();
        int ans = 0;

        for(int i = 0; i < n; i++) {
            
            if(hamsters[i] == 'H') {

                // Check if left side already has a bucket
                if(i > 0 && hamsters[i-1] == 'B') {
                    continue;
                }

                // Place bucket on right side
                else if(i < n-1 && hamsters[i+1] == '.') {
                    hamsters[i+1] = 'B';
                    ans++;
                }

                // Place bucket on left side
                else if(i > 0 && hamsters[i-1] == '.') {
                    hamsters[i-1] = 'B';
                    ans++;
                }

                // No available position
                else {
                    return -1;
                }
            }
        }

        return ans;
    }
};