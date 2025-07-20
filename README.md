
제한한 것들
- rigidbody 속성(body type, flag) 변경 불가 (초기 설정값 그대로 지속됨)
- collider 속성(density, isTrigger, halfSize, radius) 변경 불가 (초기 설정값 그대로 지속됨)
- 물체의 위치, 회전값 임의로 조절 불가. 물리 해결을 통한 변경만 가능. 직접적으로 조작 불가
- polygon의 최대 꼭짓점 수는 8개. 만약 더 추가하려면 contact의 _key 크기를 키워야됨.

TODO
- 다음 프레임에서도 충돌한 상태이긴 한데 Collision이 아니라 Trigger로 변경됐다면? 이벤트 어떻게?
- Object, Collision은 랜덤 접근 없는거 같은데 std::vector보다 std::list를 사용할까? => 그럼 예약받아서 삭제하지 않고? => obj == nullptr 처리 필요없어?


- Object, Collision 삭제를 예약으로 한 이유 => foreach를 도는 도중에 이벤트 함수에서 Object, Collision을 삭제할 수 있기 때문에
- Mat22는 float m[2][2]로 가지고 있는 것보다 cos, sin 값으로 가지고 있는 게 훨씬 빠르다.