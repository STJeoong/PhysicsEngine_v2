#pragma once
#include "Collider.h"
#include "TJPBodyStructs.h"
class CircleCollider : public Collider
{
public:
	CircleCollider(Object* obj, World* world, const CircleDef& def);
	// Collider을(를) 통해 상속됨
	virtual Vec2 supportPoint(const Vec2& v) const override;
	virtual bool isPerpendicularToEdge(const Vec2& v) const override;
	virtual bool isCircle() const override;
	virtual uint8_t edgeIdx(const Vec2& v) const override; // not used function
	virtual uint8_t pointIdx(const Vec2& v) const override; // not used function
	virtual Vec2 point(uint8_t idx) const override; // not used function
	virtual int pointCount() const override; // not used function
private:
	virtual void update() override;

	float _radius = 1.0f;
};