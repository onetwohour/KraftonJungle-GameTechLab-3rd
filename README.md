# 정찬일 — Krafton Jungle Game Tech Lab 3기 기록
---

# 주차별 기여

## W02 — 에디터 골격 · 오브젝트 모델

### 구현한 것

* `UObject` / `UClass` / `ClassRegistry` 기반 최소 타입 시스템
* `ObjectFactory`, `ObjectStore`, `UUIDService` — 오브젝트 생성·소유·식별 분리
* Editor 계층 구성: `EditorManager`, `EditorSession`, `ToolContext`, `SelectionSet`
* Translate / Rotate / Scale 기즈모와 `GizmoMath` (Ray-Torus, Ray-Plane 교차)
* Command 패턴 기반 Undo 구조 (`SpawnObjectCommand`, `DeleteObjectCommand`, `SetTransformCommand`)
* 패널 4종: Outliner, Property, Console, Stat / Toolbar
* 오일러각 → 쿼터니언 회전 전환, Orthographic 모드 피킹 보정

---

## W03 — 텍스트 렌더링 · 스프라이트

### 구현한 것

* 동적/정적 폰트 아틀라스 (`DynamicFontAtlas`, `StaticFontAtlas`)
* 빌보드 텍스트 배치 렌더러 — 문자별 드로우콜을 인덱스 버퍼 배치로 통합
* 텍스트 위치 계산을 CPU에서 버텍스 셰이더로 이관
* `ParticleSubUVComponent` — SubUV 애니메이션, 루프 옵션
* 텍스처 아틀라스 공유 및 메타데이터 기반 이미지 크기 처리
* 회전 없는 다중 선택 → 실제 다중 선택으로 확장

---

## W04 — Slate UI · 멀티 뷰포트

### 구현한 것

* ImGui와 분리된 자체 위젯 계층 `Slate` — `Widget`, `Window`, `Painter`, `SlateApplication`
* 레이아웃 위젯: `HorizontalBox`, `VerticalBox`, `Overlay`, `SplitterH/V`
* 입력 위젯: `Button`, `Dropdown`, `TextBlock`, `TransformWidget`
* 4분할 멀티 뷰포트와 `SViewport`, 뷰포트 최대화/복원 비율 유지
* 뷰포트 서비스 분리 — Input / Render / AssetInteraction / Registry
* `BlitRenderer` — 오프스크린 타겟을 화면에 합성

---

## W05 — 렌더 커맨드 구조 · 공간 분할

### 구현한 것

* `SceneProxy` / `SceneCommandBuilder` / `PassExecutor` — 씬 순회와 드로우 제출 분리
* `RenderFeature` 단위 렌더 구성 (Billboard, DebugLine, Outline, SubUV, Text)
* `BVH` + `MeshBVH` — SAH 분할, 최대 깊이 제한, 디버그 시각화
* 피킹 최적화 2단계 (Broad phase BVH → Mesh 단위 삼각형 테스트)
* `StaticMeshLODBuilder` — LOD 생성 및 프로젝트 설정 저장
* PIE 진입/종료 처리, 멀티 뷰포트 PIE, PIE 중 뷰모드 강제
* `Scene` → `Level` 전면 리네이밍

---

## W06 — 렌더 패스 파이프라인 · 데칼 · 포스트 프로세스

### 구현한 것

* `FramePipeline` / `RenderPipeline` / `SceneTargetManager` — 패스 그래프와 렌더 타겟 관리
* 패스 분류: Base / Effect / Overlay / PostProcess
* `DecalComponent` — 볼륨 데칼, 클러스터 캐시, normal rejection 옵션, 디버그 시각화
* `HeightFogComponent` — 지수 높이 포그, 인스캐터링
* FXAA 패스, Depth View, GBuffer 패스
* `FireBallComponent`, 그리드/축 렌더를 전역 플래그로 분리
* Editor / Game 프레임 렌더러 분리

---

## W07 — 라이팅 · 셰이더 인프라

### 구현한 것

* 라이트 컴포넌트 4종 — Ambient / Directional / Point / Spot + 공통 베이스
* `LightCullingCS.hlsl`, `TileDepthBoundsCS.hlsl` — 컴퓨트 셰이더 기반 클러스터 라이트 컬링
* Ortho 뷰 라이트 컬링 대응, 원자적 카운터 도입
* 톤 매핑 패스 및 UI 연동
* **셰이더 핫 리로드** — `ShaderDirectoryWatcherWin`으로 디렉터리 감시,
  `ShaderRegistry` / `ShaderRecipe` / `ShaderCompiler`로 재컴파일 및 교체
* 라이트 통계(`LightStats`)와 패스별 타이밍 계측

---

## W08 — 섀도우 매핑

### 구현한 것

* `ShadowRenderFeature` — 라이트 타입별 섀도우 맵 렌더
* VSM(Variance Shadow Map) 모멘트 패스
* PSM(Perspective Shadow Map) 실험 및 안정화
* ESM 버퍼 보장 처리
* 섀도우 맵 해상도 옵션, 샤픈 값 UI 연동, 섀도우 디버그 프리뷰
* 그림자를 받지 않는 오브젝트에 대한 패스 스킵 최적화

---

## W09 — Lua 스크립팅 계층 · 게임잼

### 구현한 것

* **Lua 바인딩 계층 20여 종** — Actor / Component / Pawn / PlayerController / Camera /
  SpringArm / Movement / Input / Math / Shape / StaticMesh / UI / SaveGame / Delegate / World
* `LuaScriptSubsystem` — 스크립트 수명 관리, 드래그 앤 드롭 등록, 한글 경로 파일 처리
* `LuaPropertyBridge` — C++ 프로퍼티를 Lua에서 읽고 쓰는 브리지
* GameFramework 구축: `Pawn`, `PlayerController`, `PawnMovementComponent`,
  `PawnOrientationComponent`, `SpringArmComponent`, `PlayerCameraManager`
* `GameplayInputRouter` — 에디터/게임 입력 소유권 분리
* **클라이언트 패키징 파이프라인** — `GamePackageBuilder`, `GamePackageManifest`,
  `GamePackageValidator`, `GamePackageSmokeTester`, DLL 동봉 및 검증
* 게임잼 결과물(Crossy Road형) — 로딩 화면, 인트로 카메라, 스코어, 슬로모

---

## W10 — FBX 임포터

### 구현한 것

* 단일 파일이던 임포터를 **책임별 모듈 20여 개로 분리** —
  `FbxGeometryReader`, `FbxSkeletonImporter`, `FbxSkinWeightImporter`,
  `FbxMorphTargetImporter`, `FbxAnimationImporter`, `FbxMaterialImporter`,
  `FbxSocketImporter`, `FbxCollisionImporter`, `FbxSceneHierarchyImporter`,
  `FbxSkeletalMeshLODBuilder`, `FbxTransformUtils`, `FbxImportValidation` 외
* 임베디드 텍스처 추출, 스태틱 메시 다중 UV, Socket / Null / Locator 임포트
* 모프 in-between shape 및 모프 애니메이션 커브 보존
* LOD threshold 임포트, additive / associate 스키닝
* 중복 버텍스 병합 최적화, 30fps 고정 샘플링 제거, UV set 이름 보존
* 본 아래 스태틱 메시를 무조건 rigid 병합하던 문제, weight 없는 본 누락 수정
* FBX 좌표축 변환 오류 수정, 스켈레탈 메시 행렬 규약 통일

---

## W11 — 애니메이션 런타임 · 에디터

### 구현한 것

* `Skeleton` / `SkeletonManager` / `AnimationManager` — 스켈레톤·시퀀스 에셋 관리
* 스켈레톤 바인딩 시스템 — 서로 다른 에셋 간 본 리매핑 호환
* 레이어드 애니메이션 베이크, 커브 가중치 지원
* `AnimationTimelinePanel` / `AnimationTransportBar` — 타임라인 편집, 스페이스바 재생 토글
* 애님 노티파이 — 생성 · 이름 변경 · 런타임 동기화 · 배지 표시
* 모프 타깃 지원 및 베지어 기반 편집, Lua 연동
* `FbxImportOptionsDialog` — 씬/애니메이션 임포트 옵션, 리임포트, 텍스처 자동 재배치
* 디스크 에셋을 런타임에 다시 읽는 애니메이션 리프레시

---

## W12 — 파티클 시스템 · GC · 리플렉션

### 구현한 것

* **파티클 시스템** — `UParticleSystem` → `UParticleEmitter` → `UParticleLODLevel` → Module 4계층
* **파티클 에디터** — 이미터 관리/복제/삭제, 모듈 프로퍼티 편집, 벡터 커브 편집기,
  LOD 추가·제거 및 모듈 공유 직렬화, Undo/Redo, Save As, 툴바 아이콘, 단축키
* `InlineFloatCurveEditor`, `FloatCurveSerialization` — 인라인 커브 편집과 직렬화
* **가비지 컬렉션** — `FReferenceCollector` 기반 마크 앤 스윕,
  `AddReferencedObjects` / `GetReferencerName` 규약, GC 토큰 스트림
* 원시 포인터를 `TObjectPtr` / `TWeakObjectPtr`로 전면 전환
* `ReflectionRegistration` — `UFUNCTION` / `UPROPERTY` / `USTRUCT` / `UENUM` 확대 적용,
  코드 생성기에 자기 점검(self-test) 플래그 추가
* `LuaBlueprintCompiler` — 노드 그래프를 Lua 소스로 컴파일, 진단(diagnostic) 출력
* `MaterialGraphAsset` / `MaterialEditorWidget` — 그래프 기반 머티리얼 편집 시작

---

## W13 — PhysX 전환 · 머티리얼 그래프 · 차량 물리

### 구현한 것

* **네이티브 물리 엔진 제거 후 PhysX 전면 전환** —
  `FPhysXPhysicsRuntime`이 `IPhysicsRuntime`을 구현하는 형태로 재설계
* `PhysicsCommandQueue` — 게임 스레드에서 핸들을 미리 예약하고 명령을 큐잉,
  시뮬레이션 후 생성 결과를 회수하는 비동기 구조
* `PhysicsWorldSnapshot` — 물리 결과를 스냅샷으로 게임 스레드에 전달 (`shared_ptr` 기반)
* `PhysXBodyBuilder` / `PhysXConstraintBuilder` / `PhysXConversion` — 바디·조인트 생성과 타입 변환
* `AddImpulse` API, 선형/각 잠금, 충돌 정책 정리, self collision 방지
* **차량 물리** — PhysX Vehicle SDK 통합, `WheeledVehiclePawn`,
  `WheeledVehicleMovementComponent`, `VehicleWheelPoseComponent`, 서스펜션·후진 기어
* **머티리얼 그래프** — `MaterialHlslGenerator`가 그래프를 HLSL로 생성,
  소스 해시 기반 컴파일 캐싱, Domain / BlendMode / ShadingModel에서 렌더 상태 도출,
  JSON Import/Export, `MaterialInstanceDynamic`
* LuaBlueprint 보강 — 디버그, `UFUNCTION` 자동 노출, `LuaDebugManager`
* 애님그래프 개선, 기즈모 머티리얼이 GC에 잡히지 않던 문제 수정

---

## W14 — 최종 게임 (세키로형 보스 액션)

### 구현한 것

* 세키로 적 AI 구조 역설계 조사 후 계층형 AI 설계
* **데이터 주도 비헤이비어 트리** —
  `BehaviorTreeAsset`(정적 그래프) → `FBehaviorTreeCompiler` → `FBTNode_*` 런타임 트리,
  `BTTasks` / `BTDecorators` / `BTServices` / `BTNodeRegistry`, 에디터 위젯 포함
* **인지 계층** — `AIPerceptionComponent`(시각), `AwarenessComponent`(청각),
  `AIBlackboardComponent`, `UtilityReasonerComponent`, `AIDecisionTraceComponent`(결정 로그)
* **길찾기** — `NavigationSystem`, `ANavMeshBoundsVolume`, `AGridNavMesh`(clearance radius 포함),
  `PathFollowingComponent`
* **전투 오케스트레이션** — `BossPhaseDirector`(페이즈), `SquadCoordinator`(동시 공격 조절),
  `EncounterComponent`, `CombatTargetRegistry`, `CombatStateComponent`, `ExecutionComponent`
* 캐릭터 정책 일원화 — `CharacterStateMachineComponent`, `CharacterLocomotionComponent`,
  `HealthComponent`, `PhaseComponent`
* 시네마틱 — `CameraCinematicActor`, `CinematicWaypointComponent`, `BossIntroDirector`(Lua),
  `PerlinNoiseCameraShake`, `AnimNotify_CameraShake`
* 게임 정책을 Lua Blueprint로 이관, 보스 브레인 스크립트(`samurai_boss_brain.lua`)
* 보스 상체 피격 레이어, 경직 페이즈 제한, 공격 다양화, 점프·래그돌 정상화

---

# 대표 작업 3선

## 1. FBX 임포터 모듈 분리 (W10)

한 파일에 뭉쳐 있던 임포터를 20여 개 모듈로 나눴습니다.
스켈레탈 메시가 깨질 때 축 변환 · 바인드 포즈 · 스킨 웨이트 · 본 계층 중
어디가 틀렸는지 좁힐 수 없었던 게 이유입니다.
분리 후 좌표축 오류, 클러스터 없는 바인드 포즈, 본 아래 스태틱 메시 rigid 병합 문제를
각각 독립적으로 고칠 수 있었습니다.

## 2. GC와 `TObjectPtr` 전환 (W12–W13)

파티클 시스템을 붙이면서 이미터–모듈–머티리얼 사이 순환 참조로 누수가 발생했습니다.
`FReferenceCollector`가 참조 이름을 함께 기록(`FGCReferenceEdge`)하도록 만들어
어떤 객체가 누구를 붙잡고 있는지 추적 가능하게 했고,
엔진 전반의 원시 포인터를 `TObjectPtr` / `TWeakObjectPtr`로 전환했습니다.

## 3. PhysX 런타임 재설계 (W13)

자체 물리 엔진을 걷어내고 PhysX로 옮기면서, 단순 호출 래핑 대신
**명령 큐 + 스냅샷** 구조를 택했습니다.
게임 스레드는 핸들을 미리 예약하고 명령만 큐에 넣은 뒤 결과 스냅샷을 읽고,
시뮬레이션은 그 사이에 독립적으로 진행됩니다.
이 구조 덕분에 같은 주에 PhysX Vehicle SDK를 추가로 얹을 수 있었습니다.
