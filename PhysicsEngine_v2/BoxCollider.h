#pragma once
#include "Vec2.h"
#include "Collider.h"
#include "TJPBodyStructs.h"
class BoxCollider : public Collider
{
public:
	BoxCollider(Object* obj, const BoxDef& def);
	// Collider을(를) 통해 상속됨
	virtual Vec2 supportPoint(const Vec2& v) const override;
	virtual bool isPerpendicularToEdge(const Vec2& v) const override;
	virtual constexpr bool isCircle() const override;
	virtual uint8_t edgeIdx(const Vec2& v) const override;
	virtual uint8_t pointIdx(const Vec2& v) const override;
	virtual Vec2 point(uint8_t idx) const override;
	virtual int pointCount() const override;
	virtual std::pair<float, float> project(const Vec2& axis) const override;
private:
	virtual void update() override;

	Vec2 _halfSize = {};
	Vec2 _points[4];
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