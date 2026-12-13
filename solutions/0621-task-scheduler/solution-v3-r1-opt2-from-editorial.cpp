class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        if (n == 0)
            return tasks.size();
        vector<int> freq(26, 0);
        int maxFreq = 0;

        for (auto task : tasks) {
            ++freq[task - 'A'];
            if(freq[task-'A'] > maxFreq)
                maxFreq = freq[task-'A'];
        }

        int maxCount = 0;
        for (int f : freq) {
            if (f == maxFreq) {
                ++maxCount;
            }
        }

        int frameSlots = (maxFreq - 1) * (n + 1) + maxCount;
        return max(static_cast<int>(tasks.size()), frameSlots);

    }
};