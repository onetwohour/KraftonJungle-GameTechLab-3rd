# KraftonEngine 연출 시스템 로직 명세서 (Logic.md)

본 문서는 KraftonEngine 내에서 카메라 제어, 포스트 프로세스 효과, 그리고 시간 제어(Slowmotion) 시스템의 상호작용 및 세부 로직을 설명합니다.

---

## 1. 카메라 시스템 아키텍처 (Camera System)

### 1.1 PlayerCameraManager (`APlayerCameraManager`)
엔진의 카메라 연출을 총괄하는 중앙 오케스트레이터입니다.
- **역할**: 
    - 활성 카메라(`ActiveCamera`)와 대기 카메라(`PendingCamera`) 간의 블렌딩 관리.
    - 카메라 모디파이어(`UCameraModifier`) 체인을 유지 및 순회하며 최종 뷰 계산.
    - 계산된 최종 데이터를 `OutputCameraComponent`에 주입하여 렌더러로 전달.
- **핵심 데이터 흐름**:
    1. `UpdateCamera`: 매 프레임 호출되어 현재 카메라의 위치/회전/POV 정보를 획득.
    2. `ApplyCameraModifiers`: 등록된 모든 모디파이어를 우선순위에 따라 순회하며 데이터를 수정.
    3. `ApplyCameraView`: 최종 수정된 `FCameraView`를 출력 카메라에 반영.

### 1.2 카메라 모디파이어 (`UCameraModifier`)
카메라의 속성(위치, 회전, FOV, 포스트 프로세스)을 동적으로 변조하는 베이스 클래스입니다.
- **로직**:
    - `Alpha`: 효과의 강도를 결정하는 0.0 ~ 1.0 사이의 값.
    - `AlphaInTime / AlphaOutTime`: 효과가 켜지고 꺼질 때의 보간 시간.
    - `ModifyCamera`: 자식 클래스에서 오버라이드하여 실제 변조 로직을 구현하는 핵심 함수.

---

## 2. 주요 시각 효과 로직

### 2.1 Camera Shake (`UCameraShakeModifier`)
카메라에 무작위 진동이나 특정 패턴의 흔들림을 추가합니다.
- **작동 원리**:
    - 지정된 주파수(Frequency)와 진폭(Amplitude)을 기반으로 매 프레임 오프셋을 계산.
    - 계산된 오프셋을 `InOutView.Location`과 `InOutView.Rotation`에 가산.
    - 주로 피격, 폭발 등 충격 전달 시 사용.
- **Lua 연동**: `Player.controller:StartCameraShake(intensity, duration, ...)`

### 2.2 Vignette (`UVignetteModifier`)
화면 테두리를 어둡게 하거나 특정 색상으로 덮는 효과입니다.
- **작동 원리**:
    - `UCameraModifier`를 상속받아 구현됨.
    - `Alpha` 값에 따라 `1.0(효과 없음)`에서 `TargetIntensity(효과 최대)` 사이를 보간.
    - `InOutView.PostProcess.VignetteIntensity`와 `VignetteColor`를 직접 수정.
    - **안정성**: 특정 카메라 객체가 아닌 `CameraManager`에서 관리되므로 카메라가 바뀌어도 효과가 유지됨.
- **Lua 연동**: `Player.controller:StartVignette(intensity, color, duration)`

### 2.3 Fade Out (`UCameraFadeModifier`)
화면 전체를 특정 색상(주로 검은색)으로 서서히 덮는 효과입니다.
- **작동 원리**:
    - `InOutView.PostProcess.FadeAlpha` 값을 0.0에서 1.0까지 변화시킴.
    - 렌더러는 이 Alpha 값을 받아 최종 렌더링 결과 위에 해당 색상을 오버레이함.
- **Lua 연동**: `Player.controller:StartFadeIn(duration, targetAlpha, color)`

---

## 3. 시간 제어 시스템 (Slowmotion)

### 3.1 Slowmotion (`World.StartSlomo`)
엔진 전체의 시간 흐름(`DeltaTime`)을 조절하는 시스템입니다.
- **작동 원리**:
    - `UWorld` 레벨에서 관리되는 `TimeDilation` 값을 변경.
    - `Tick` 함수에 전달되는 `DeltaTime`이 이 배율에 영향을 받아 작아지거나 커짐.
    - 물리 연산, 애니메이션, 스크립트 실행 속도가 모두 동기화되어 느려짐.
- **사용 예시**: 플레이어 사망 시 `World.StartSlomo(0.2, 3.0)`을 호출하여 3초 동안 0.2배속으로 연출.

---

## 4. 로직 요약 도표

| 기능 | 관리 주체 | 수정 대상 데이터 | 주요 용도 |
| :--- | :--- | :--- | :--- |
| **Camera Manager** | `APlayerController` | `FCameraView` (Total) | 카메라 전환 및 시스템 통합 관리 |
| **Camera Shake** | `CameraManager` | Location, Rotation | 피격, 충돌 등 타격감 전달 |
| **Vignette** | `CameraManager` | PostProcess.Vignette | 사망 연출, 경고 상태, 집중 효과 |
| **Fade Out** | `CameraManager` | PostProcess.FadeAlpha | 씬 전환, 게임 오버 시 암전 |
| **Slowmotion** | `UWorld / Engine` | Global DeltaTime | 극적인 순간 강조, 사망 연출 |

---

## 5. Lua 에서의 제어 Flow

1. **이벤트 발생**: (예: `OnOverlap`에서 차량 충돌 감지)
2. **명령 하사**: Lua에서 `Player.controller:StartVignette(...)` 또는 `World.StartSlomo(...)` 호출.
3. **C++ 실행**: 엔진 레벨에서 해당 모디파이어 활성화 및 `Tick`에 따른 보간 시작.
4. **렌더링**: `CameraManager`가 최종 합산된 데이터를 렌더 파이프라인으로 전송.
5. **결과**: 화면에 흔들림, 슬로모션, 붉은 Vignette가 동시에 적용된 연출 출력.
