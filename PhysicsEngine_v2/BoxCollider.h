#pragma once
#include "Vec2.h"
#include "Collider.h"
#include "TJPBodyStructs.h"
class BoxCollider : public Collider
{
public:
	BoxCollider(Object* obj, const BoxDef& def);
	// Collider을(를) 통해 상속됨
	virtual Vec2 supportPoint(const Vec2& v, bool useMargin) const override;
	virtual bool isPerpendicularToEdge(const Vec2& v) const override;
	virtual constexpr bool isCircle() const override;
	virtual std::pair<Vec2, Vec2> edge(const Vec2& v) const override;
	virtual std::pair<float, float> project(const Vec2& axis) const override;
private:
	virtual void update() override;

	Vec2 _halfSize = {};
	Vec2 _points[4];
	Vec2 _marginPoints[4];
};

// points는 시계방향


/* y
* 
* [3]=====[0]
*  |       |
*  |       |
*  |       |
* [2]=====[1] x
*/