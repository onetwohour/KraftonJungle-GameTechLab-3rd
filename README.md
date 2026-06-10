# Krafton Jungle Game Tech Lab 3rd

Krafton Jungle Game Tech Lab 3기 과정의 자체 엔진 결과물입니다.

총 14주차로 진행되었으며, 각 주차별 학습 내용을 정리한 레포지토리입니다.

## Tech Stack

| Category  | Stack                                     |
| --------- | ----------------------------------------- |
| Language  | C++20, HLSL, Lua                          |
| Graphics  | DirectX 11                                |
| Platform  | Win32                                     |
| UI        | ImGui                                     |
| Scripting | LuaJIT, Sol2                              |
| Asset     | OBJ, FBX SDK                              |
| Physics   | PhysX                                     |
| Build     | Visual Studio 2022, MSBuild, Batch Script |

---

## Repository Structure

```text
.
├── README.md
└── weeks
    ├── W01
    ├── W02
    ├── W03
    ├── W04
    ├── W05
    ├── W06
    ├── W07
    ├── W08
    ├── W09
    ├── W10
    ├── W11
    ├── W12
    ├── W13
    └── W14
```

---

# Weekly Implementation

## W01 — Game Loop / Standalone Game

### 구현한 것

* Win32 기반 실행 환경 구성
* 기본 게임 루프 작성
* 입력 처리
* 게임 시작 / 종료 / 재시작 흐름
* 간단한 게임 규칙 구현
* 실행 파일 빌드
* 결과물 제출용 문서 정리

이 주차에서 만든 것은 거창한 엔진 기능은 아니지만, 이후 모든 주차의 기준점이 되었습니다.

화면을 띄우고, 입력을 받고, 매 프레임 상태를 갱신하는 흐름을 먼저 잡았습니다.

---

## W02 — Math / Camera / Basic 3D Rendering

### 구현한 것

* `FVector`, `FVector4`, `FMatrix` 구현
* Model / View / Projection 변환 적용
* Vertex Shader로 MVP Matrix 전달
* 키보드 / 마우스 기반 카메라 이동
* `UObject` 기반 최상위 객체 구조 설계
* Primitive Object 렌더링
* 기본 Editor Viewport 조작

엔진의 뼈대가 되는 기초 수학 규약과 구조를 설계하는 주차였습니다.

이때 만든 수학 구조와 카메라는 이후 Picking, Gizmo, Shadow, Animation 계산에 계속 사용됩니다.

---

## W03 — Texture / Sprite / Debug Rendering / Scene Manager

### 구현한 것

* Texture Mapping
* UV 좌표 처리
* Texture Atlas
* Sprite / Billboard Rendering
* Screen-Aligned Quad
* 실시간 Font Rendering
* Object UUID 표시
* Batch Line Rendering
* World Grid Rendering
* AABB 계산 및 시각화
* Scene Manager 구현
* Resize 대응
* ShowFlag 기반 Debug Toggle

Batch Line Rendering과 AABB 렌더링은 단순 디버그 기능처럼 보이지만,
실제로는 Picking, 충돌 확인, Physics Debug, Bone Debug 같은 기능을 만들 때 계속 쓰이는 기반 기능입니다.

---

## W04 — Engine / Editor / Client 구조 분리

### 구현한 것

* `Engine`, `Editor`, `Client`, `ObjViewer` 실행 대상 분리
* 공용 Engine Layer 정리
* Editor 전용 기능과 Runtime 기능 분리
* ViewportClient 구조 정리
* OBJ 모델 확인용 ObjViewer 구성
* Asset / Renderer / World / Object 코드 영역 정리
* 빌드 스크립트 정리

이 주차부터 코드를 기능별로 추가하는 방식에서
실행 대상별로 역할을 나누는 방식으로 정리했습니다.

Editor는 씬을 편집하는 도구,
Client는 게임 실행용 런타임,
ObjViewer는 모델 검수와 변환을 위한 전용 툴로 분리했습니다.

---

## W05 — PIE / World / Actor-Component

### 구현한 것

* PIE, Play In Editor 구조 구현
* Editor World / Game World 분리
* World Context 관리
* `UWorld` 구현
* `ULevel` 구현
* Actor / Component 구조 확장
* Object Duplication
* BeginPlay / Tick / EndPlay 흐름 정리
* TextRenderComponent
* BillboardComponent
* Texture 선택 UI

에디터에서 보고 있는 월드와 실제 게임이 실행되는 월드는 같아 보이지만, 내부적으로는 달라야 합니다.

이 주차에서는 Editor World를 복제해 PIE World를 만들고,
게임 실행 중 변경이 편집용 월드를 망가뜨리지 않도록 분리했습니다.

이 구조는 이후 Lua Script, Physics, Final Game 제작에 그대로 이어집니다.

---

## W06 — Scene Depth / Height Fog / Post Process

### 구현한 것

* Scene Depth ViewMode
* Depth Buffer 시각화
* Full Screen Quad
* Post Process Pass
* HeightFogComponent
* Fog ShowFlag
* Exponential Height Fog
* Basic Inscattering Fog
* FireBallComponent
* RotationMovementComponent
* ProjectileMovementComponent
* FXAA

이전까지는 Mesh를 바로 화면에 그리는 구조에 가까웠다면,
이 주차부터는 중간 렌더 타겟을 만들고 여러 패스를 거쳐 최종 이미지를 만드는 방식으로 확장했습니다.

Post Process 구조를 만든 뒤에는 Fog, Depth View, FXAA 같은 화면 단위 효과를 붙일 수 있게 되었습니다.

---

## W07 — Light

### 구현한 것

* Light Component 구조 추가
* `AmbientLightComponent` 구현
* `DirectionalLightComponent` 구현
* `PointLightComponent` 구현
* `SpotLightComponent` 구현
* 공통 Light 기반 클래스 정리
* Light 색상 / 세기 / 방향 / 범위 / 각도 파라미터 처리
* Shader 공통 라이트 구조체 정리
* Ambient Light 계산
* Directional Light 계산
* Point Light 감쇠 계산
* Spot Light cone attenuation 계산
* Specular / Diffuse 조명 계산
* Scene Lighting Shader 분리
* Clustered Local Light 처리를 위한 GPU 구조 준비
* Light 관련 Property 편집 흐름 추가
* 여러 Light가 동시에 존재하는 장면 처리

### 의미

W07의 핵심은 “라이트 컴포넌트가 장면 안의 렌더링 결과에 직접 영향을 주는 구조”를 만든 점입니다.

단순히 색을 곱하는 수준이 아니라,
Ambient / Directional / Point / Spot Light를 서로 다른 타입으로 나누고,
각 라이트의 위치, 방향, 범위, 각도, 세기를 GPU로 전달해 픽셀 셰이더에서 조명 계산을 수행했습니다.

---

## W08 — Light / Shadow Mapping

### 구현한 것

* Light Perspective 기반 Shadow Mapping
* Perspective Shadow Mapping
* Directional Light Shadow
* Point Light Shadow
* Spot Light Shadow
* 여러 Light 동시 처리
* `bCastShadows` 옵션
* Shadow Map 해상도 조절
* Shadow Bias / Slope Bias
* PCF 기반 Soft Shadow
* Shadow Map Debug View
* Shadow ShowFlag / Stat
* VSM / Shadow Atlas / Cascade Shadow Map 확장 구조

Shadow는 렌더링 파이프라인 전체를 이해해야 구현할 수 있는 기능이었습니다.

빛의 시점에서 한 번 렌더링하고,
카메라 시점에서 다시 그릴 때 Shadow Map을 참조해 그림자 여부를 판단했습니다.

이 과정에서 Depth, Render Target, Shader Resource View, Bias 문제를 함께 다뤘습니다.

---

## W09 — Lua Script / Game Jam

### 구현한 것

* LuaJIT 엔진 통합
* Sol2 기반 C++ / Lua Binding
* ScriptComponent 구현
* Lua Script 실행
* BeginPlay / Tick 이벤트 연결
* Hit / Overlap Event를 Lua로 전달
* Lua 기반 게임 규칙 작성
* Coroutine 구현
* Game Jam 결과물 제작
* 스코어 / 재시작 / 종료 흐름 구현

이전까지 게임 로직은 C++ 코드에 강하게 묶여 있었습니다.
이 주차부터는 Actor의 동작과 게임 규칙을 Lua Script로 작성할 수 있게 되었습니다.

덕분에 게임 로직을 빠르게 수정하고 테스트할 수 있었고,
엔진 코드와 콘텐츠 코드를 분리하는 흐름을 만들었습니다.

---

## W09+ — Camera Effects / Game Feel

### 구현한 것

* APlayerCameraManager
* UCameraModifier
* Camera Shake
* Letter Box
* Fade In / Fade Out
* Spring Arm
* Camera Transition
* Hit Stop
* Hit Squash
* Knock Back
* Slomo
* Global Time Dilation
* ImGui Curve Editor

### 의미

이 주차는 기능이 “동작하는 것”과 “게임처럼 느껴지는 것”의 차이를 다룬 주차였습니다.

같은 충돌 이벤트라도 카메라 흔들림, 짧은 정지, 슬로모션, 넉백이 붙으면 플레이 감각이 달라집니다.
엔진 기능이 플레이 경험으로 연결되는 지점을 구현했습니다.

---

## W10 — FBX / Skeletal Mesh / CPU Skinning

### 구현한 것

* FBX SDK 통합
* FBX 파일 파싱
* Skeletal Mesh 로딩
* Bone Hierarchy 처리
* Vertex Weight 처리
* Bone Offset Matrix 처리
* Reference Pose 렌더링
* CPU Skinning
* SkeletalMeshComponent
* SkeletalMesh Viewer
* Bone Hierarchy Tree
* FBX Binary Bake 구조
* StaticMesh Import 확장

### 의미

이 주차는 수학과 데이터 구조가 모두 중요했습니다.

Bone, Weight, Offset Matrix, 계층 Transform 중 하나만 어긋나도 메시가 깨지기 때문에,
렌더링 코드뿐 아니라 FBX 데이터 구조를 함께 이해해야 했습니다.

---

## W11 — Animation Runtime

### 구현한 것

* Animation Clip 데이터 처리
* Keyframe 기반 Transform 계산
* Translation / Rotation / Scale 보간
* Bone Local Transform 계산
* 계층 구조를 따라 Global Transform 계산
* Animation Tick 처리
* Loop / Play 상태 관리
* SkeletalMeshComponent와 Animation 연결

W10이 “뼈대가 있는 모델을 읽고 그리는 것”이었다면,
W11은 그 모델을 시간에 따라 움직이게 만드는 주차였습니다.

Animation은 매 프레임 현재 시간을 기준으로 Pose를 다시 계산해야 합니다.
그래서 렌더링, Tick, Component, Asset 구조가 함께 맞물려야 했습니다.

---

## W12 — Physics Integration

### 구현한 것

* Physics Scene 구성
* RigidBody Component
* Collider Component
* Static / Dynamic Body 구분
* Physics Step 처리
* Transform 동기화
* Hit / Overlap Event
* Physics Debug Draw
* Lua Event와 충돌 이벤트 연결
* Runtime Physics 테스트

물리를 붙이는 과정에서 가장 중요한 것은 Transform의 기준을 정하는 것이었습니다.

렌더링 쪽 Actor Transform과 물리 엔진의 Transform이 따로 놀면,
화면에 보이는 위치와 실제 충돌 위치가 달라집니다.

이 주차에서는 물리 시뮬레이션 결과가 Actor / Component 구조와 자연스럽게 연결되도록 정리했습니다.

---

## W13 — Physics Asset / Ragdoll / Particle / Material

### 구현한 것

* Physics Asset Editor
* Skeletal Mesh와 Physics Body 연결
* Ragdoll Simulation
* Physics Body Debug Rendering
* Physics ShowFlag / Stat
* Vehicle Physics 실험
* Depth of Field
* PhysX SDK 통합
* Particle System
* Sprite Particle
* Mesh Particle
* Beam Particle
* Ribbon Particle
* GPU Instancing
* Particle Collision
* Translucent Rendering
* Material Instance

Ragdoll은 Skeletal Mesh, Animation, Physics가 함께 맞아야 하고,
Particle은 Renderer, Material, Lifetime, Emitter 구조가 같이 돌아가야 합니다.

단일 기능을 구현했다기보다, 엔진 안의 여러 시스템을 실제 게임 기능처럼 연결한 주차였습니다.

---

## W14 — Final Game

### 구현한 것

* 자체 엔진 기반 최종 게임 제작
* 지금까지 만든 Component 활용
* Lua Script 기반 게임 로직 작성
* 게임 시작 / 진행 / 종료 / 재시작 흐름
* 스코어 시스템
* 키보드 / 마우스 / 게임패드 입력
* 조작 안내 화면
* Splash / Intro / Credit / Cut Scene
* Editor Build
* Standalone Build
* 패키징 스크립트 정리

---

# Feature Timeline

| Week | Main Feature         | What Changed                                  |
| ---- | -------------------- | --------------------------------------------- |
| W01  | Game Loop            | 실행 가능한 게임 구조 작성                               |
| W02  | 3D Math / Camera     | 3D 월드와 카메라 기반 렌더링 시작                          |
| W03  | Texture / Debug Draw | Sprite, Font, Grid, AABB, Scene Manager 추가    |
| W04  | Engine Structure     | Engine / Editor / Client / ObjViewer 분리       |
| W05  | PIE / World          | Editor World와 Game World 분리                   |
| W06  | Post Process         | Scene Depth, Fog, Full Screen Pass 구현         |
| W07  | Editor Tooling       | Viewport, Selection, Gizmo 작업 흐름 정리           |
| W08  | Shadow               | Light별 Shadow Mapping 구현                      |
| W09  | Lua Script           | 게임 로직을 Lua로 분리                                |
| W09+ | Game Feel            | Camera Shake, Hit Stop, Slomo 구현              |
| W10  | Skeletal Mesh        | FBX, Bone, Weight, CPU Skinning 구현            |
| W11  | Animation            | Animation Clip과 Runtime Pose 계산               |
| W12  | Physics              | RigidBody, Collider, Collision Event 통합       |
| W13  | Ragdoll / Particle   | Physics Asset, Ragdoll, Particle, Material 확장 |
| W14  | Final Game           | 자체 엔진으로 최종 게임 제작                              |

---

# Architecture

```mermaid
flowchart TD
    WinMain --> Engine
    Engine --> Renderer
    Engine --> World
    Engine --> Input
    Engine --> Asset
    Engine --> Physics

    World --> Actor
    Actor --> Component

    Engine --> Editor
    Engine --> Client
    Engine --> ObjViewer

    Editor --> Viewport
    Editor --> Outliner
    Editor --> PropertyPanel
    Editor --> ContentBrowser

    Component --> ScriptComponent
    Component --> MeshComponent
    Component --> LightComponent
    Component --> ColliderComponent
    Component --> ParticleComponent
```

---

# Core Systems

## Rendering

* DirectX 11 기반 렌더링
* Vertex / Index Buffer
* Constant Buffer
* Texture Mapping
* Sprite / Billboard
* Debug Line
* Scene Depth
* Post Process
* Shadow Mapping
* Particle Rendering
* Translucent Rendering

## Editor

* Viewport
* Outliner
* Property Panel
* Gizmo
* Selection
* ShowFlag
* Stat
* Content Browser
* SkeletalMesh Viewer
* Physics Asset Editor

## Object Model

* UObject
* Actor
* Component
* SceneComponent
* World
* Level
* World Context
* Editor World / Game World
* PIE

## Scripting

* LuaJIT
* Sol2 Binding
* ScriptComponent
* BeginPlay / Tick
* Hit / Overlap Event
* Coroutine
* Lua 기반 게임 로직

## Asset / Animation

* OBJ Import
* FBX Import
* Static Mesh
* Skeletal Mesh
* Bone Hierarchy
* CPU Skinning
* Animation Clip
* Keyframe Interpolation

## Physics / FX

* PhysX
* RigidBody
* Collider
* Physics Asset
* Ragdoll
* Particle System
* Material Instance
* Depth of Field

---

# Build

최종 주차 기준 실행은 `weeks/W14`를 기준으로 확인합니다.

```bat
cd weeks/W14
GenerateProjectFiles.bat
```

Visual Studio에서 솔루션을 열고 빌드합니다.

```text
KraftonEngine.sln
```

주차에 따라 다음 스크립트가 포함되어 있습니다.

```bat
GameBuild.bat
ReleaseBuild.bat
PackageRelease.bat
```

---