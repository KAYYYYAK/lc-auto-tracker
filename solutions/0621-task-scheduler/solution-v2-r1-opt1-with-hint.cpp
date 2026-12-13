class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        if (n == 0)
            return tasks.size();
        vector<int> count(26, 0);
        priority_queue<int> pq;
        queue<int> freezeQueue;
        int freezeQueueSize = 0;

        for (int i = 0; i < n + 1; ++i) {
            freezeQueue.emplace(-1);
        }

        for (auto task : tasks) {
            ++count[task - 'A'];
        }

        for (int charCount : count) {
            if (charCount != 0)
                pq.emplace(charCount);
        }

        int ans = 0;
        while (!pq.empty() || freezeQueueSize > 0) {
            ++ans;
            if (freezeQueue.front() != -1) {
                pq.emplace(freezeQueue.front());
                --freezeQueueSize;
            }
            freezeQueue.pop();
            int nextTask = -1;

            if (!pq.empty()) {
                int task = pq.top();    
                if (task > 1) {
                    nextTask = task -1;
                    ++freezeQueueSize;
                } 
                pq.pop();
            } 
            freezeQueue.emplace(nextTask);
        }
        return ans;
    }
};