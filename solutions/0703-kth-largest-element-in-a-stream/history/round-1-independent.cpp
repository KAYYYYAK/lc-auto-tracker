class KthLargest {
public:
    KthLargest(int k, vector<int>& nums) {
        capSize = k;
        for (const auto& num : nums) {
            add(num);
        }
    }

    int add(int val) {
        if (pq.size() < capSize) {
            pq.push(val);
            return pq.top();
        } 
        else if (pq.top() < val) {
            pq.pop();
            pq.push(val);
            return pq.top();
        } else {
            return pq.top();
        }
    }

private:
    priority_queue<int, vector<int>, greater<>> pq;
    int capSize;
};

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */