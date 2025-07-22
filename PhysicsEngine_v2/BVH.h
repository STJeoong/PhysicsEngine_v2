#pragma once
#include <vector>
#include <span>
#include "AABB.h"
#include "FastStack.h"
#include "FastVector.h"
#include "ObjectPool.h"
#include "BVHNode.h"

class Collider;
class BVH
{
public:
    BVH();
    ~BVH() { delete _root; }
    BVHNode* insert(Collider* collider);
    void remove(BVHNode* node);
    void move(Collider* collider); // sweepAABB = 물체의 시작위치AABB + 물체의 마지막위치AABB, displacement : 변위
    const FastVector<std::pair<BVHNode*, BVHNode*>>& makeCandidates(const std::span<BVHNode*>& queryNodes);
private:
    void insertLeaf(BVHNode* leaf); // 균형을 유지하면서 새로운 leaf 노드를 적절한 위치에 위치시킴
    void removeLeaf(BVHNode* leaf);
    BVHNode* findBestSibling(BVHNode* leaf);
    void fixUpwards(BVHNode* node);
    BVHNode* balance(BVHNode* a);
    void rr(BVHNode* a);
    void ll(BVHNode* a);
    float cost(BVHNode* node, const AABB& aabb) const;

    int _nodeID = -1; // TODO : overflow?
    ObjectPool<BVHNode> _pool;
    BVHNode* _root = nullptr;
};
