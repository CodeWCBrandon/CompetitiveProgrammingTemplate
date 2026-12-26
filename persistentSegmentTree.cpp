struct PersistentSegtree{
    struct Node{
        ll val = 0;
        int left = -1;
        int right = -1;
    };

    vector<Node> segTree;
    vector<ll> time, checkpoint;
    ll N = 2;

    PersistentSegtree(ll n)
    {
        while(N < n) N *= 2;
        segTree.resize(2 * N);
        for(int i = 1; i < N; ++i)
        {
            segTree[i].left = 2 * i;
            segTree[i].right = 2 * i + 1;
        }
        time.push_back(1);
        checkpoint.push_back(1);
    }

    ll queryTemplate(ll currNode, ll leftNode, ll rightNode, ll leftQuery, ll rightQuery)
    {
        if(leftNode > rightQuery || rightNode < leftQuery) return 0;
        if(leftQuery <= leftNode && rightNode <= rightQuery) return segTree[currNode].val;

        ll mid = (leftNode + rightNode) / 2;
        return queryTemplate(segTree[currNode].left, leftNode, mid, leftQuery, rightQuery) + 
                queryTemplate(segTree[currNode].right, mid + 1, rightNode, leftQuery, rightQuery);
    }

    ll updateTemplate(ll currNode, ll leftNode, ll rightNode, ll idx, ll val)
    {
        if(leftNode > idx || rightNode < idx) return -1;
        if(idx <= leftNode && rightNode <= idx)
        {
            segTree.push_back({val, -1, -1});
            return segTree.size() - 1;
        }

        ll mid = (leftNode + rightNode) / 2;

        int ret = -1;
        if(idx <= mid)
        {
            ret = updateTemplate(segTree[currNode].left, leftNode, mid, idx, val);
            ll candVal = segTree[ret].val + segTree[segTree[currNode].right].val;
            segTree.push_back({candVal, ret, segTree[currNode].right});
            return segTree.size() - 1;
        }else{
            ret = updateTemplate(segTree[currNode].right, mid + 1, rightNode, idx, val); 
            ll candVal = segTree[ret].val + segTree[segTree[currNode].left].val;
            segTree.push_back({candVal, segTree[currNode].left, ret});
            return segTree.size() - 1;
        }
    }

    void save()
    {
        checkpoint.push_back(time.back());
    }

    ll query(ll left, ll right, ll idx)
    {
        return queryTemplate(time[idx], 0, N - 1, left, right);
    }

    void update(ll idx, ll val, ll timeIdx)
    {
        time.push_back(updateTemplate(time[timeIdx], 0, N - 1, idx, val));
    }
};
