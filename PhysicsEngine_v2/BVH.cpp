#include "pch.h"
#include "BVH.h"
#include "Collider.h"
#include "Object.h"
#include "LayerFilter.h"

#pragma region public
BVH::BVH() : _pool([](BVHNode* node) { node->_height = 0; node->_moved = false; node->_parent = node->_left = node->_right = nullptr; }) {}
BVHNode* BVH::insert(Collider* collider)
{
    BVHNode* node = _pool.get();
    // fatten aabb
    Vec2 r{ BVH::FATTEN_AABB, BVH::FATTEN_AABB };
    node->_aabb = collider->aabb();
    node->_aabb += r;
    node->_aabb -= r;
    node->_collider = collider;
    node->_moved = true;
    this->insertLeaf(node);
    return node;
}
void BVH::remove(BVHNode* node)
{
    this->removeLeaf(node);
    _pool.release(node);
}
bool BVH::move(BVHNode* node, const AABB& sweepAABB, const Vec2& displacement)
{
    Vec2 r{ BVH::FATTEN_AABB, BVH::FATTEN_AABB };
    AABB fatAABB = sweepAABB;
    fatAABB += r;
    fatAABB -= r;

    Vec2 predictMovement = displacement * BVH::PREDICT_MULTIPLIER;
    fatAABB += predictMovement;

    const AABB& treeAABB = node->_aabb;
    if (treeAABB.contains(sweepAABB))
    {
        AABB hugeAABB = fatAABB;
        hugeAABB += r * 4.0f;
        hugeAABB -= r * 4.0f;
        if (hugeAABB.contains(treeAABB)) return false;
    }
    this->removeLeaf(node);
    node->_aabb = fatAABB;
    this->insertLeaf(node);
    node->_moved = true;
    return true;
}
void BVH::makeCandidates(const std::vector<BVHNode*>& queryNodes, FastVector<std::pair<BVHNode*, BVHNode*>>& candidates)
{
    for (BVHNode* queryNode : queryNodes)
    {
        const AABB& queryAABB = queryNode->_aabb;
        _stk.clear();
        _stk.push(_root);
        while (!_stk.empty())
        {
            BVHNode* node = _stk.top();
            _stk.pop();
            if (!queryAABB.overlaps(node->_aabb)) continue;
            if (queryNode == node) continue;
            if (!node->isLeaf())
            {
                _stk.push(node->_left);
                _stk.push(node->_right);
                continue;
            }
            Collider* colliderA = node->collider();
            Collider* colliderB = queryNode->collider();
            Object& objA = colliderA->attachedObj();
            Object& objB = colliderB->attachedObj();
            auto it = std::find(colliderA->overlapped().begin(), colliderA->overlapped().end(), colliderB);
            if (node->_moved && queryNode->_moved && node < queryNode) continue;
            if (!LayerFilter::detectable(colliderA->layer(), colliderB->layer()) || &objA == &objB || it != colliderA->overlapped().end() ||
                ((!colliderA->isTrigger() && !colliderB->isTrigger()) && (objA.type() != BodyType::DYNAMIC && objB.type() != BodyType::DYNAMIC)) ||
                ((colliderA->isTrigger() || colliderB->isTrigger()) && (objA.type() == BodyType::STATIC && objB.type() == BodyType::STATIC)))
                continue;
            candidates.push_back({ std::min(node, queryNode), std::max(node, queryNode) });
        }
    }
    for (BVHNode* queryNode : queryNodes)
        queryNode->_moved = false;
}
#pragma endregion

#pragma region private
void BVH::insertLeaf(BVHNode* leaf)
{
    if (_root == nullptr)
    {
        _root = leaf;
        _root->_parent = nullptr;
        return;
    }

    BVHNode* sibling = this->findBestSibling(leaf);
    BVHNode* oldParent = sibling->_parent;
    BVHNode* newParent = _pool.get();
    newParent->_parent = oldParent;
    newParent->_collider = nullptr;
    newParent->_aabb = leaf->_aabb + sibling->_aabb;
    newParent->_height = sibling->_height + 1;
    newParent->_left = sibling;
    newParent->_right = leaf;
    sibling->_parent = newParent;
    leaf->_parent = newParent;

    if (oldParent != nullptr)
    {
        if (oldParent->_left == sibling)
            oldParent->_left = newParent;
        else
            oldParent->_right = newParent;
    }
    else
        _root = newParent;
    this->fixUpwards(newParent);
}
void BVH::removeLeaf(BVHNode* leaf)
{
    if (leaf == _root)
    {
        _root = nullptr;
        return;
    }

    BVHNode* parent = leaf->_parent;
    BVHNode* grandParent = parent->_parent;
    BVHNode* sibling;
    if (parent->_left == leaf)
        sibling = parent->_right;
    else
        sibling = parent->_left;
    sibling->_parent = grandParent;

    if (grandParent == nullptr)
    {
        _root = sibling;
        return;
    }
    if (grandParent->_left == parent)
        grandParent->_left = sibling;
    else
        grandParent->_right = sibling;
    this->fixUpwards(grandParent);
}
BVHNode* BVH::findBestSibling(BVHNode* leaf)
{
    BVHNode* cur = _root;
    while (!cur->isLeaf()) // node != leaf 면 left, right모두 -1이 아님. 반대로 node == leaf면 둘다 -1임.
    {
        BVHNode* left = cur->_left;
        BVHNode* right = cur->_right;

        float area = cur->_aabb.perimeter();
        AABB combinedAABB = cur->_aabb + leaf->_aabb;
        float combinedArea = combinedAABB.perimeter();
        float cost = 2.0f * combinedArea; // 새로운 group AABB를 만드는 비용 ( 현재 노드가 나타내는 그룹과 새로운 리프노드가 합쳐져서 새로운 그룹을 생성 ). 왜 2를 곱하는 진 모르겠음.
        float inheritanceCost = 2.0f * (combinedArea - area); // 기존의 group AABB를 확장하는 비용 ( 왼쪽 or 오른쪽 자식 그룹에 리프노드 추가 )

        float leftCost = inheritanceCost + this->cost(left, leaf->_aabb); // 왼쪽 자식 그룹에 추가할 비용
        float rightCost = inheritanceCost + this->cost(right, leaf->_aabb); // 오른쪽 자식 그룹에 추가할 비용

        if (cost < leftCost && cost < rightCost) break;
        cur = leftCost < rightCost ? left : right;
    }
    return cur;
}
void BVH::fixUpwards(BVHNode* node)
{
    while (node != nullptr)
    {
        node = this->balance(node);

        BVHNode* left = node->_left;
        BVHNode* right = node->_right;

        node->_height = 1 + std::max(left->_height, right->_height);
        node->_aabb = left->_aabb + right->_aabb;

        node = node->_parent;
    }
}
BVHNode* BVH::balance(BVHNode* a)
{
    if (a->isLeaf() || a->_height < 2) return a;
    BVHNode* b = a->_left;
    BVHNode* c = a->_right;
    int balance = b->_height - c->_height;
    if (balance < -1) // R
    {
        BVHNode* f = c->_left;
        BVHNode* g = c->_right;
        if (f->_height > g->_height) // RL 상태 : LL -> RR
        {
            this->ll(c);
            this->rr(a);
            return f;
        }
        else // RR 상태 : RR
        {
            this->rr(a);
            return c;
        }
    }
    if (balance > 1) // L
    {
        BVHNode* d = b->_left;
        BVHNode* e = b->_right;
        if (d->_height > e->_height) // LL 상태
        {
            this->ll(a);
            return b;
        }
        else // LR 상태 : RR -> LL
        {
            this->rr(b);
            this->ll(a);
            return e;
        }
    }
    return a;
}
void BVH::rr(BVHNode* a)
{
    BVHNode* b = a->_left;
    BVHNode* c = a->_right;
    BVHNode* f = c->_left;
    BVHNode* g = c->_right;
    BVHNode* oldParent = a->_parent;

    c->_aabb = a->_aabb;
    c->_parent = oldParent;
    c->_left = a;
    a->_parent = c;
    a->_right = f;
    f->_parent = a;
    a->_aabb = b->_aabb + f->_aabb;
    a->_height = std::max(b->_height, f->_height) + 1;
    c->_height = std::max(a->_height, g->_height) + 1;

    if (oldParent == nullptr)
        _root = c;
    else
    {
        if (oldParent->_left == a)
            oldParent->_left = c;
        else
            oldParent->_right = c;
    }
}
void BVH::ll(BVHNode* a)
{
    BVHNode* b = a->_left;
    BVHNode* c = a->_right;
    BVHNode* d = b->_left;
    BVHNode* e = b->_right;
    BVHNode* oldParent = a->_parent;

    b->_aabb = a->_aabb;
    b->_parent = oldParent;
    a->_left = e;
    e->_parent = a;
    a->_parent = b;
    b->_right = a;
    a->_aabb = c->_aabb + e->_aabb;
    a->_height = std::max(c->_height, e->_height) + 1;
    b->_height = std::max(a->_height, d->_height) + 1;

    if (oldParent == nullptr)
        _root = b;
    else
    {
        if (oldParent->_left == a)
            oldParent->_left = b;
        else
            oldParent->_right = b;
    }
}
float BVH::cost(BVHNode* node, const AABB& aabb) const
{
    AABB combinedAABB = node->_aabb + aabb;
    float combinedArea = combinedAABB.perimeter();

    float cost = combinedArea;
    if (!node->isLeaf())
    {
        float oldArea = node->_aabb.perimeter();
        cost = (combinedArea - oldArea);
    }

    return cost;
}
#pragma endregion

const float BVH::FATTEN_AABB = 0.1f;
const float BVH::PREDICT_MULTIPLIER = 4.0f;