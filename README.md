
제한한 것들
- rigidbody 속성(body type, flag) 변경 불가 (초기 설정값 그대로 지속됨)
- collider 속성(density, isTrigger, halfSize, radius) 변경 불가 (초기 설정값 그대로 지속됨)
- 물체의 위치, 회전값 임의로 조절 불가. 물리 해결을 통한 변경만 가능. 직접적으로 조작 불가
- CircleCollider 제거. 대신 PolygonCollider 추가 => Collider는 BoxCollider, PolygonCollider만 존재

TODO
- 다음 프레임에서도 충돌한 상태이긴 한데 Collision이 아니라 Trigger로 변경됐다면? 이벤트 어떻게?
- Object, Collision은 랜덤 접근 없는거 같은데 std::vector보다 std::list를 사용할까? => 그럼 예약받아서 삭제하지 않고? => obj == nullptr 처리 필요없어?


- 새로운 충돌은 epa & generateContact, 기존 충돌은 기존 정보로 갱신?

- Object, Collision 삭제를 예약으로 한 이유 => foreach를 도는 도중에 이벤트 함수에서 Object, Collision을 삭제할 수 있기 때문에