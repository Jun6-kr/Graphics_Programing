# CraftEngine Graphics Programming Log

이 `Graphics_Programing` 저장소는 **Direct3D 11 / Win32 기반 그래픽스 프로그래밍 구현 기록**을 관리합니다.

이 프로젝트의 기록은 두 트랙으로 나눕니다.

- **Review**: 이전에 구현한 내용을 다시 설명하고 개념을 정리한 복습 기록
- **DevLog**: 그날 새로 배우면서 실제 코드에 추가한 구현 내용

DevLog는 Git commit과 diff를 근거로 작성하며, 코드에서 확인되지 않는 의도는 임의로 보완하지 않습니다.

## Project scope

현재 프로젝트는 `CraftEngine`이라는 작은 그래픽스/게임 엔진 구조를 직접 구현하면서 다음 영역을 학습하는 것을 목표로 합니다.

- Win32 Window 생성 및 Message 처리
- Engine Loop / Frame 제어
- Direct3D 11 Device / DeviceContext
- DXGI Swap Chain / Back Buffer
- Render Target / Depth-Stencil
- Vertex / Index Buffer
- Shader / Input Layout
- Viewport / Rasterizer / Output Merger
- 이후 Texture, Transform, Camera 등 렌더링 파이프라인 확장

## Structure

```text
README.md                       # 프로젝트 및 DevLog 운영 기준
Questions.md                    # 질문·답변 통합 기록

Study/
├─ 2026-09-22.md              # 기존 Review 기록
└─ 2026-09-23.md              # 기존 Review 기록

DevLog/
├─ TEMPLATE.md                 # 일일 기록 템플릿
└─ daily/
   └─ YYYY-MM-DD.md            # 날짜별 구현 기록
```

기존 Review 문서는 `Study/` 위치를 유지하고, DevLog는 저장소 루트의 `DevLog/` 디렉터리에서 별도로 관리합니다.

## DevLog 작성 기준

### Implementation

해당 날짜의 commit에서 실제로 추가하거나 변경한 코드입니다.

예:

- `CreateSwapChain()` 구현
- Vertex Buffer 생성
- HLSL Shader 추가
- Viewport 바인딩

### Learned

그 구현을 통해 새로 다룬 기술 개념입니다.

단, commit/diff만으로 학습 의도를 확인할 수 없는 경우에는 코드에서 직접 확인되는 범위까지만 기록합니다.

예:

- Swap Chain과 HWND 연결
- RTV를 통한 Render Target 지정
- Vertex/Index Buffer의 역할

### Questions & Answers

구현이나 복습 과정에서 직접 남긴 질문은 저장소 루트의 [`Questions.md`](Questions.md) 한 곳에서 관리합니다. 질문 당시 몰랐던 부분과 새로 알게 된 내용을 함께 기록하고, 날짜별 DevLog나 Study 문서에는 같은 내용을 중복해서 작성하지 않습니다.

```text
Q. 질문 원문 또는 핵심 질문

몰랐던 부분
→ 질문하게 된 혼동이나 비어 있던 개념

알게 된 내용
→ 답변을 통해 이해한 원리와 코드상의 의미

관련 코드
→ 질문이 발생한 파일·클래스·함수

남은 질문
→ 아직 확인하지 못한 후속 내용
```

- 코드 주석으로 남긴 질문에는 기존처럼 바로 아래에 `[CODEX 답변]`을 추가합니다.
- 질문과 답변의 문서 원본은 `Questions.md`에만 기록합니다.
- 구현 중 질문은 관련 DevLog와 코드 위치를, 복습 중 질문은 관련 Study 문서를 출처로 연결합니다.
- 아직 답을 확정할 수 없는 내용은 추측하지 않고 `남은 질문`으로 표시합니다.

### Problem / Solved

코드 변경이나 commit 메시지에서 실제 문제와 해결 과정이 확인되는 경우 기록합니다.

문제가 명확하지 않으면 임의로 만들어내지 않습니다.

### Decision

구현에서 확인되는 주요 기술 선택을 기록합니다.

예:

- `D3D_DRIVER_TYPE_HARDWARE`
- Double Buffering
- `DXGI_SWAP_EFFECT_FLIP_DISCARD`
- Shader Model 5.0

선택한 **이유**가 commit이나 대화에 남아 있지 않으면 이유를 추측해서 작성하지 않습니다.

### Issue

미완성 코드, TODO, 잘못된 설정 가능성, 후속 확인이 필요한 항목을 기록합니다.

확정된 버그와 단순 검토 필요 항목은 구분해서 작성합니다.

### Next

다음 구현 단계가 commit, 코드, 또는 해당 날짜의 학습 흐름에서 명확하게 확인되는 경우 기록합니다.

### Review Checklist

나중에 직접 다시 확인할 가치가 있는 코드나 개념을 체크리스트로 남깁니다.

## Update workflow

1. 실제 구현 commit의 작성 날짜를 기준으로 `DevLog/daily/YYYY-MM-DD.md`를 사용합니다.
2. 같은 날짜의 구현 commit은 하나의 문서에 누적합니다.
3. 문서만 추가하는 DevLog commit은 구현 내역으로 다시 기록하지 않습니다.
4. 가능한 경우 commit SHA와 관련 파일을 함께 기록합니다.
5. 기존 기록은 보존하고 같은 내용은 중복 작성하지 않습니다.
6. 코드에서 확인되지 않은 의도나 학습 내용을 사실처럼 적지 않습니다.
7. Review에서 정리한 개념과 DevLog의 구현 기록은 서로 섞지 않습니다.
8. 코드 질문은 주석 바로 아래에 답변을 남기고, 전체 질문 기록은 `Questions.md` 한 곳에서 관리합니다.
9. `Questions.md`에는 질문 원문, 몰랐던 부분, 알게 된 내용, 관련 코드·문서, 남은 질문을 함께 기록합니다.
10. 날짜별 DevLog와 Study 문서에는 Q&A 본문을 중복하지 않고 필요할 때 `Questions.md`의 항목 ID만 연결합니다.

## Daily logs

- [2026-09-22](DevLog/daily/2026-09-22.md) — CraftEngine 초기 구성, Win32 Window/Engine Loop, Direct3D11 기본 렌더링 파이프라인, Shader 및 Math 코드
- [2026-09-28](DevLog/daily/2026-09-28.md) — Vector2 사칙연산 확장, Vector3·Matrix4 클래스 추가
- [2026-09-30](DevLog/daily/2026-09-30.md) — Window Resize 처리, Matrix4 이동·크기 변환, 회전 API 스텁
- [2026-10-01](DevLog/daily/2026-10-01.md) — Matrix4 축별·복합 회전 구현, Window 크기 상태 갱신, Clear Color 변경
- [2026-10-06](DevLog/daily/2026-10-06.md) — Transform 클래스, World Matrix, Dynamic Constant Buffer 및 Vertex Shader 변환 추가
- [2026-10-07](DevLog/daily/2026-10-07.md) — Engine·Game 프로젝트 분리, Render Command 처리, Transform Constant Buffer 바인딩
- [2026-10-08](DevLog/daily/2026-10-08.md) — Component·Actor·Level 구조, 지연 추가·삭제, Gameplay 수명주기와 Render 제출 연결
- [2026-10-12](DevLog/daily/2026-10-12.md) — Test Level·회전 Actor 구성, Level 생성 경로 수정, Frame별 Render Command 정리
- [2026-10-13](DevLog/daily/2026-10-13.md) — StaticMesh 리소스 분리, Mesh 기반 Render Command, Mesh·Material·Draw Call·FBX 메모 정리
- [2026-10-14](DevLog/daily/2026-10-14.md) — Shader 리소스 분리, 객체별 Mesh·Shader 제출, Draw Call과 Pass 학습 메모 정리
- [2026-10-15](DevLog/daily/2026-10-15.md) — StaticMeshComponent 렌더 제출, 정보 전달 파이프라인, 배칭·Shader Compile·모델 Import 메모 정리
- [2026-10-16](DevLog/daily/2026-10-16.md) — LookAt 뷰 행렬, 그래픽스 파이프라인 단계, 동차좌표·SRT·외적·카메라 역변환 정리
- [2026-10-19](DevLog/daily/2026-10-19.md) — Camera View Constant Buffer, HLSL b1 바인딩, SV_POSITION·NDC·Projection 메모 정리
- [2026-10-20](DevLog/daily/2026-10-20.md) — PCH·Build-time Shader Compile, CSO Load, View Frustum·FOV·Perspective Projection X/Y 유도
- [2026-10-22](DevLog/daily/2026-10-22.md) — CameraComponent, View·Projection 제출, 원근 투영·카메라 역변환 행렬, WVP Constant Buffer 연결
- [2026-10-23](DevLog/daily/2026-10-23.md) — Depth Stencil Texture·View, 깊이 테스트 연결, Yellow Shader, Forward·Deferred·G-Buffer 메모 정리
- [2026-10-27](DevLog/daily/2026-10-27.md) — stb_image 기반 이미지 로드 시작, Texture 클래스 추가, Resource와 View의 분리·바인딩 메모
- [2026-10-28](DevLog/daily/2026-10-28.md) — Vertex UV 속성, Input Layout·Shader 입력 연결, Texture2D·SRV·Sampler 구현과 UV Mapping 메모
- [2026-10-29](DevLog/daily/2026-10-29.md) — Texture Render Command 연결, UV 보간·Sampling, Shader Semantic·Rasterizer·Sampler·Material 메모
- [2026-11-02](DevLog/daily/2026-11-02.md) — Material 추상화, Shader별 Resource 구성과 Binding 책임 분리
- [2026-11-03](DevLog/daily/2026-11-03.md) — Win32 Keyboard Message, Frame 기반 Down·Up·Hold 입력 상태와 UE·XInput 관계
- [2026-11-04](DevLog/daily/2026-11-04.md) — Mouse Button·Position·Delta 입력과 inline 함수의 의미·주의점
- [2026-11-20](DevLog/daily/2026-11-20.md) — Asset Importer 프로젝트, Source·Imported 경로 분리, Assimp·Batch 실행 환경 구성
- [2026-11-23](DevLog/daily/2026-11-23.md) — Craft Texture Binary Format, stb_image RGBA 변환, Binary 직렬화와 상대 출력 경로
- [2026-11-24](DevLog/daily/2026-11-24.md) — 확장자별 Texture Import 연결, Mesh Asset 구조·Binary Writer와 Assimp Import 초기 구성
- [2026-11-26](DevLog/daily/2026-11-26.md) — Assimp 기반 FBX 변환, 서브 메시 인덱스 범위, AssetManager 바이너리 로드와 캐시
- [2026-11-27](DevLog/daily/2026-11-27.md) — 변환 애셋의 렌더링 연결, 메시 읽기 순서 수정, 깊이 리소스의 DSV·SRV 활용
- [2026-11-30](DevLog/daily/2026-11-30.md) — 방향광 상수 버퍼, 픽셀 단위 램버트 조명, 노멀 보간과 역전치
- [2026-12-01](DevLog/daily/2026-12-01.md) — 방향광 액터·컴포넌트, Half-Lambert 곡선, 상수 버퍼 패킹과 Blinn–Phong 메모
- [2026-12-02](DevLog/daily/2026-12-02.md) — 카메라 위치 전달과 Blinn–Phong 정반사, 임포터 애셋 복사
- [2026-12-03](DevLog/daily/2026-12-03.md) — 머티리얼 상수 버퍼와 정반사 맵, CPU에서 픽셀 셰이더까지의 데이터 흐름
- [2026-12-04](DevLog/daily/2026-12-04.md) — 탄젠트 공간 노멀 매핑, TBN 변환과 지구 텍스처
