class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        if (n == 0)
            return tasks.size();
        vector<pair<int, int>> count;
        count.reserve(26);
        priority_queue<int> pq;
        queue<int> freezeQueue;
        int freezeQueueSize = 0;

        for (int i = 0; i < n + 1; ++i) {
            freezeQueue.emplace(-1);
        }

        for (int i = 0; i < 26; ++i) {
            count.emplace_back(i, 0);
        }

        for (auto& task : tasks) {
            ++count[task - 'A'].second;
        }

        for (const auto& charCount : count) {
            if (charCount.second != 0)
                pq.emplace(charCount.second);
        }

        int ans = 0;
        while (!pq.empty() || freezeQueueSize != 0) {
            int interval = n;
            ++ans;
            if (freezeQueue.front() != -1) {
                pq.push(freezeQueue.front());
                --freezeQueueSize;
            }
            freezeQueue.pop();

            if (!pq.empty()) {
                int task = pq.top();
                if (task != 1) {
                    freezeQueue.push(task - 1);
                    ++freezeQueueSize;
                } else {
                    freezeQueue.emplace(-1);
                }
                pq.pop();
            } else {
                freezeQueue.emplace(-1);
            }
        }
        return ans;
    }
};