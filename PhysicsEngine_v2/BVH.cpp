#include "pch.h"
#include "BVH.h"

#pragma region public
BVH::BVH() : _root(BVH::NULL_NODE), _freeNode(0), _cnt(0), _capacity(16)
{
    _nodes.resize(_capacity);
    for (int i = 0; i < _capacity; ++i)
    {
        _nodes[i].parent = i + 1;
        _nodes[i].height = -1;
    }
    _nodes[_capacity - 1].parent = BVH::NULL_NODE;
}
int BVH::insert(void* userData, const AABB& aabb)
{
    int node = this->allocate();
    // fatten aabb
    Vec2 r{ BVH::FATTEN_AABB, BVH::FATTEN_AABB };
    _nodes[node].aabb = aabb;
    _nodes[node].aabb += r;
    _nodes[node].aabb -= r;
    _nodes[node].userData = userData;
    _nodes[node].moved = true;
    this->insertLeaf(node);
    return node;
}
void BVH::remove(int id)
{
    this->removeLeaf(id);
    this->release(id);
}
bool BVH::move(int id, const AABB& sweepAABB, const Vec2& displacement)
{
    Vec2 r{ BVH::FATTEN_AABB, BVH::FATTEN_AABB };
    AABB fatAABB = sweepAABB;
    fatAABB += r;
    fatAABB -= r;

    Vec2 predictMovement = displacement * BVH::PREDICT_MULTIPLIER;
    fatAABB += predictMovement;

    const AABB& treeAABB = _nodes[id].aabb;
    if (treeAABB.contains(sweepAABB))
    {
        AABB hugeAABB = fatAABB;
        hugeAABB += r * 4.0f;
        hugeAABB -= r * 4.0f;
        if (hugeAABB.contains(treeAABB)) return false;
    }
    this->removeLeaf(id);
    _nodes[id].aabb = fatAABB;
    this->insertLeaf(id);
    _nodes[id].moved = true;
    return true;
}
void* BVH::getData(int id) const { return _nodes[id].userData; }
const AABB& BVH::getAABB(int id) const { return _nodes[id].aabb; }
void BVH::makeCandidates(const std::vector<int>& queryIDs, std::vector<std::pair<int, int>>& candidates)
{
    for (int queryID : queryIDs)
    {
        const AABB& queryAABB = _nodes[queryID].aabb;
        _stk.clear();
        _stk.push(_root);
        while (!_stk.empty())
        {
            int id = _stk.top();
            _stk.pop();
            if (!queryAABB.overlaps(_nodes[id].aabb)) continue;
            if (queryID == id) continue;
            if (!_nodes[id].isLeaf())
            {
                _stk.push(_nodes[id].left);
                _stk.push(_nodes[id].right);
                continue;
            }
            if (_nodes[id].moved && _nodes[queryID].moved && id < queryID) continue;
            candidates.push_back({ std::min(id, queryID), std::max(id, queryID) });
        }
    }
    for (int queryID : queryIDs)
        _nodes[queryID].moved = false;
}
#pragma endregion

#pragma region private
void BVH::insertLeaf(int leaf)
{
    if (_root == BVH::NULL_NODE)
    {
        _root = leaf;
        _nodes[_root].parent = BVH::NULL_NODE;
        return;
    }

    int sibling = this->findBestSibling(leaf);
    int oldParent = _nodes[sibling].parent;
    int newParent = this->allocate();
    _nodes[newParent].parent = oldParent;
    _nodes[newParent].userData = nullptr;
    _nodes[newParent].aabb = _nodes[leaf].aabb + _nodes[sibling].aabb;
    _nodes[newParent].height = _nodes[sibling].height + 1;
    _nodes[newParent].left = sibling;
    _nodes[newParent].right = leaf;
    _nodes[sibling].parent = newParent;
    _nodes[leaf].parent = newParent;

    if (oldParent != BVH::NULL_NODE)
    {
        if (_nodes[oldParent].left == sibling)
            _nodes[oldParent].left = newParent;
        else
            _nodes[oldParent].right = newParent;
    }
    else
        _root = newParent;
    this->fixUpwards(newParent);
}
void BVH::removeLeaf(int leaf)
{
    if (leaf == _root)
    {
        _root = BVH::NULL_NODE;
        return;
    }

    int parent = _nodes[leaf].parent;
    int grandParent = _nodes[parent].parent;
    int sibling;
    if (_nodes[parent].left == leaf)
        sibling = _nodes[parent].right;
    else
        sibling = _nodes[parent].left;
    _nodes[sibling].parent = grandParent;
    this->release(parent);

    if (grandParent == BVH::NULL_NODE)
    {
        _root = sibling;
        return;
    }
    if (_nodes[grandParent].left == parent)
        _nodes[grandParent].left = sibling;
    else
        _nodes[grandParent].right = sibling;
    this->fixUpwards(grandParent);
}
int BVH::findBestSibling(int leaf)
{
    int idx = _root;
    while (!_nodes[idx].isLeaf()) // node != leaf 면 left, right모두 -1이 아님. 반대로 node == leaf면 둘다 -1임.
    {
        int left = _nodes[idx].left;
        int right = _nodes[idx].right;

        float area = _nodes[idx].aabb.perimeter();
        AABB combinedAABB = _nodes[idx].aabb + _nodes[leaf].aabb;
        float combinedArea = combinedAABB.perimeter();
        float cost = 2.0f * combinedArea; // 새로운 group AABB를 만드는 비용 ( 현재 노드가 나타내는 그룹과 새로운 리프노드가 합쳐져서 새로운 그룹을 생성 ). 왜 2를 곱하는 진 모르겠음.
        float inheritanceCost = 2.0f * (combinedArea - area); // 기존의 group AABB를 확장하는 비용 ( 왼쪽 or 오른쪽 자식 그룹에 리프노드 추가 )

        float leftCost = inheritanceCost + this->cost(left, _nodes[leaf].aabb); // 왼쪽 자식 그룹에 추가할 비용
        float rightCost = inheritanceCost + this->cost(right, _nodes[leaf].aabb); // 오른쪽 자식 그룹에 추가할 비용

        if (cost < leftCost && cost < rightCost) break;
        idx = leftCost < rightCost ? left : right;
    }
    return idx;
}
void BVH::fixUpwards(int idx)
{
    while (idx != BVH::NULL_NODE)
    {
        idx = this->balance(idx);

        int left = _nodes[idx].left;
        int right = _nodes[idx].right;

        _nodes[idx].height = 1 + std::max(_nodes[left].height, _nodes[right].height);
        _nodes[idx].aabb = _nodes[left].aabb + _nodes[right].aabb;

        idx = _nodes[idx].parent;
    }
}
int BVH::balance(int iA)
{
    if (_nodes[iA].isLeaf() || _nodes[iA].height < 2) return iA;
    int iB = _nodes[iA].left;
    int iC = _nodes[iA].right;
    int balance = _nodes[iB].height - _nodes[iC].height;
    if (balance < -1) // R
    {
        int iF = _nodes[iC].left;
        int iG = _nodes[iC].right;
        if (_nodes[iF].height > _nodes[iG].height) // RL 상태 : LL -> RR
        {
            this->ll(iC);
            this->rr(iA);
            return iF;
        }
        else // RR 상태 : RR
        {
            this->rr(iA);
            return iC;
        }
    }
    if (balance > 1) // L
    {
        int iD = _nodes[iB].left;
        int iE = _nodes[iB].right;
        if (_nodes[iD].height > _nodes[iE].height) // LL 상태
        {
            this->ll(iA);
            return iB;
        }
        else // LR 상태 : RR -> LL
        {
            this->rr(iB);
            this->ll(iA);
            return iE;
        }
    }
    return iA;
}
void BVH::rr(int iA)
{
    int iC = _nodes[iA].right;
    int iF = _nodes[iC].left;
    int iG = _nodes[iC].right;
    int oldParent = _nodes[iA].parent;
    Node& A = _nodes[iA];
    Node& C = _nodes[iC];
    Node& F = _nodes[iF];
    Node& G = _nodes[iG];

    C.aabb = A.aabb;
    C.parent = oldParent;
    C.left = iA;
    A.parent = iC;
    A.right = iF;
    F.parent = iA; // 이걸 안해줘서 무한루프 돌았음.
    A.aabb = _nodes[A.left].aabb + F.aabb;
    A.height = std::max(_nodes[A.left].height, F.height) + 1;
    C.height = std::max(A.height, G.height) + 1;

    if (oldParent == BVH::NULL_NODE)
        _root = iC;
    else
    {
        if (_nodes[oldParent].left == iA)
            _nodes[oldParent].left = iC;
        else
            _nodes[oldParent].right = iC;
    }
}
void BVH::ll(int iA)
{
    int iB = _nodes[iA].left;
    int iD = _nodes[iB].left;
    int iE = _nodes[iB].right;
    int oldParent = _nodes[iA].parent;
    Node& A = _nodes[iA];
    Node& B = _nodes[iB];
    Node& D = _nodes[iD];
    Node& E = _nodes[iE];

    B.aabb = A.aabb;
    B.parent = oldParent;
    A.left = iE;
    E.parent = iA; // 이걸 안해줬었음.
    A.parent = iB;
    B.right = iA;
    A.aabb = _nodes[A.right].aabb + E.aabb;
    A.height = std::max(_nodes[A.right].height, E.height) + 1;
    B.height = std::max(A.height, D.height) + 1;

    if (oldParent == BVH::NULL_NODE)
        _root = iB;
    else
    {
        if (_nodes[oldParent].left == iA)
            _nodes[oldParent].left = iB;
        else
            _nodes[oldParent].right = iB;
    }
}
int BVH::allocate()
{
    if (_freeNode == BVH::NULL_NODE)
    {
        int oldCapacity = _capacity;
        _capacity *= 2;
        _nodes.resize(_capacity);
        for (int i = oldCapacity; i < _capacity; ++i)
        {
            _nodes[i].parent = i + 1;
            _nodes[i].height = -1;
        }
        _nodes[_capacity - 1].parent = BVH::NULL_NODE;
        _freeNode = oldCapacity;
    }
    int node = _freeNode;
    _freeNode = _nodes[node].parent; // _freeNode를 다음 미사용중인 노드로 옮김
    _nodes[node].parent = BVH::NULL_NODE;
    _nodes[node].left = BVH::NULL_NODE;
    _nodes[node].right = BVH::NULL_NODE;
    _nodes[node].height = 0;
    _nodes[node].moved = false;
    ++_cnt;
    return node;
}
void BVH::release(int node)
{
    _nodes[node].parent = _freeNode;
    _nodes[node].height = -1;
    _freeNode = node;
    --_cnt;
}
float BVH::cost(int i, const AABB& aabb) const
{
    AABB combinedAABB = _nodes[i].aabb + aabb;
    float combinedArea = combinedAABB.perimeter();

    float cost = combinedArea;
    if (!_nodes[i].isLeaf())
    {
        float oldArea = _nodes[i].aabb.perimeter();
        cost = (combinedArea - oldArea);
    }

    return cost;
}
#pragma endregion

const float BVH::FATTEN_AABB = 0.1f;
const float BVH::PREDICT_MULTIPLIER = 4.0f;