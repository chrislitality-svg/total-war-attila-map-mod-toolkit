<p align="center">
  <img src="../images/hero.jpg" alt="희미한 육각 격자가 겹쳐진 동아시아 수묵 전역 지도" width="100%">
</p>

<h1 align="center">Total War: ATTILA 맵 모드 툴킷</h1>

<p align="center">
  <b>Total War 모드를 소프트웨어처럼 만드세요.</b><br>
  실전 엔지니어링 핸드북, 재사용 가능한 CLI·라이브러리, 차세대 아키텍처 명세, 그리고 라이브 사례 연구:<br>
  재현 가능한 빌드, 오프라인 게이트, 격리된 스크립트, 모든 것을 바닐라와 견주어 측정합니다.
</p>

<p align="center">
  <a href="../../README.md">English</a> ·
  <a href="README.zh-CN.md">简体中文</a> ·
  <a href="README.zh-TW.md">繁體中文</a> ·
  <a href="README.ja.md">日本語</a> ·
  <b>한국어</b> ·
  <a href="README.ru.md">Русский</a>
</p>

<p align="center">
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/actions/workflows/ci.yml/badge.svg"></a>
  <a href="https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit/releases"><img alt="Release" src="https://img.shields.io/github/v/release/chrislitality-svg/total-war-attila-map-mod-toolkit?label=release"></a>
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases"><img alt="All Under Heaven Mod" src="https://img.shields.io/badge/All%20Under%20Heaven-Play%20Mod%20(macOS)-b8860b"></a>
  <img alt="Python" src="https://img.shields.io/badge/python-3.10%20%7C%203.12-3776ab">
  <img alt="Lua" src="https://img.shields.io/badge/Lua-5.1%20%2F%20LuaJIT-2c2d72">
  <img alt="Game data" src="https://img.shields.io/badge/game%20data-not%20included-8a2b1d">
  <a href="../../LICENSE"><img alt="License" src="https://img.shields.io/badge/license-NC%20Share--Alike-4c1"></a>
</p>

<p align="center">
  <b><i>천하대동 (All Under Heaven)</i> 플레이하기:</b>
  <a href="https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806">Steam 창작마당 (Windows 체크만으로 실행)</a> ·
  <a href="https://github.com/chrislitality-svg/all-under-heaven-release/releases">macOS 릴리스</a> ·
  <a href="https://www.huyicun.cloud/theword/">로드맵</a> ·
  <a href="https://discord.gg/A76Hmd9Fz">Discord</a>
</p>

---

## 이것은 무엇인가

작은 Total War 모드는 손으로 만듭니다. 팩을 열고, 몇 줄을 고치고, 게임을 실행해서 확인합니다. 큰 모드는 이 방식으로 감당이 안 됩니다. 확장된 캠페인 지도, 스크립트 메커니즘, 바이너리 UI 레이아웃, 수백 개의 유닛, 여러 언어의 텍스트, 그리고 여러 제작자(또는 병렬 AI 에이전트)가 동시에 일하기 시작하면 같은 세 가지가 계속 문제를 일으킵니다.

- **빌드에 무엇이 들어 있는지 아무도 말하지 못합니다.** 팩을 그 자리에서 고쳤습니다. 한 곳을 고친 수정이 다른 곳을 망가뜨렸는데, 어느 수정인지 알 수 없습니다.
- **게임이 유일한 테스트입니다.** 확인할 때마다 실행, 로딩 화면, 그리고 지켜보는 사람이 필요해서, 결국 플레이어가 문제를 찾아냅니다.
- **수정이 정착하지 않습니다.** 같은 함정이 몇 주마다 돌아오고, 그때마다 다른 사람이 밟습니다.

이 저장소는 서기 395년의 동아시아·중앙아시아를 더하는 ATTILA용 무료 대형 모드 *[천하대동 (All Under Heaven)](#사례-연구-천하대동)*(Windows Steam 창작마당 및 macOS 배포 중)을 만들고 운영하며 구축한 네 개의 엔지니어링 계층을 담고 있습니다.

| 층 | 내용 | 대상 |
|---|---|---|
| **[핸드북](../handbook/README.md) 및 [차세대 아키텍처](../NEXT_GEN_ARCHITECTURE.md)** | 11개 장, 약 220개의 실전 함정 기록(증상, 원인, 해결, 확인 방법, 적용 범위) 및 차세대 캠페인 설계 명세(단일 도시 속주 + 가상화 문화 통치, 매크로 존 `ΔZ`, `< 3 ms` Turn Bus 교역 회랑, Warscape 공성 매트릭스). | Total War 모드를 설계·제작하는 모든 사람 |
| **[`twkit/`](../../twkit/README.md) (`v0.4.0`)** | 재사용 가능한 CLI와 Python/Lua 라이브러리: PFH4/PFH5 팩, 바이너리 UI 파서·무손실 직렬화·클론·린터(`twkit uic`), Steam 창작마당 4필드 VDF 생성·단조 해시 잠금·4방향 사후 검증(`twkit workshop`), 출처·시대착오 감사, 64 KB 초과 Lua 세이브 상태, 격리 번들러와 린터(`char_class_pattern` 포함), DB 단계 게이트, 배포 세트 충돌 검사, `SHA256SUMS` 고정, PS 5.1 릴리스 게이트. | 스크립트, UI, 데이터, 창작마당 배포를 다루는 모더 |
| **[템플릿](../../templates/README.md)과 [스킬](../../skills/total-war-mod-engineering/SKILL.md)** | 바로 쓸 수 있는 명세서, 작업 지시서, 납품 보고서, 릴리스 체크리스트, [Single-Writer Map-Reduce 4배턴 명세](../../templates/08-swarm-baton-spec.md), AI 에이전트 스킬. | 팀과 AI 협업 워크플로 |
| **캠페인 지도 및 엔진 패치 파이프라인** | 캠페인 지도 바이너리 전부의 컴파일러, 결정적 지형 파이프라인, 바닐라로 보정한 지도 검출기 9종(`mapcheck`), 그리고 비트 단위 재현 빌드를 지원하는 Windows "체크만으로 실행" 인메모리 엔진 패치 + 무손실 ESF 워커([`tools/auh_tick/`](../../tools/auh_tick), `1.0.5E B14g`, 58개 패치 지점). | 지도 제작자 및 엔진 도구 개발자 |

> **게임 파일은 전혀 포함하지 않으며, 앞으로도 포함하지 않습니다.** 모든 도구는 *직접 설치한* 게임을 읽습니다. 팩, 추출 에셋, `.dll`/`.esf` 바이너리, 빌드 결과물은 `.gitignore`, CI 위생 테스트, 비밀 정보 스캔으로 철저히 차단됩니다.

## 수명 주기

큰 모드는 6단계 엔지니어링 파이프라인으로 진행합니다. 먼저 실현 가능성과 역사 검증, 중간에 서로 분리된 네 개의 제작 레인, 이어서 단일 작성자 통합 패키징, 마지막으로 계층형 테스트와 창작마당 4방향 온라인 검증입니다.

```mermaid
flowchart LR
    P1[1. 실현 가능성<br/><i>ch.00 · pack</i>] --> P2[2. 출처와 감사<br/><i>ch.05 · source-gate</i>]
    P2 --> P3[3. 청사진<br/><i>세력 · 밸런스 · 지도</i>]
    P3 --> P4[4. 병렬 레인<br/><i>지도 · 2D/UI · 3D · 데이터/Lua</i>]
    P4 --> P5[5. 감사와 패키징<br/><i>step/uic/pins/workshop</i>]
    P5 --> P6[6. L0–L6 테스트와 릴리스<br/><i>ch.07 · ch.08 · readback</i>]
    P6 -. 교훈을 게이트로 .-> P1
```

| 단계 | 다음 단계 전의 게이트 | 여기 있는 도구와 템플릿 |
|---|---|---|
| 1. 실현 가능성 | 하드 한계 확인, 정식 포맷(PFH4, ESF, UIC `Version077..097`) 바이트 단위 왕복 일치, 바닐라 기준값 측정 | [`twkit.pack`](../../twkit/pack.py), [`twkit.ui`](../../twkit/ui/README.md), [`01-feasibility-study.md`](../../templates/01-feasibility-study.md) |
| 2. 출처와 감사 | 모든 행에 출처 기재, 시대착오·사후 명칭 0건, 불확실한 항목은 `to_verify`로 명시 | [`twkit.design.source_gate`](../../twkit/design/source_gate.py), [`02-historical-audit.md`](../../templates/02-historical-audit.md) |
| 3. 청사진 | 세력, 유닛 능력치, 메카닉, 아트 목록, 지도 그래프에 바닐라 비교 기준 포함 및 4배턴 범위 확정 | [`03-design-spec.md`](../../templates/03-design-spec.md), [`04-work-order-brief.md`](../../templates/04-work-order-brief.md), [`08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) |
| 4A–C. 지도, 2D/UI, 3D | 바닐라 서쪽과 로직 정합(`mapcheck`), 바이너리 UI `twkit uic lint` 통과, 1배율 아이콘·3D 키트 바닐라 병렬 대조 | [`tools/mapcheck/`](../../tools/mapcheck), [`twkit.ui.uic`](../../twkit/ui/uic.py), [`pytools/`](../../pytools), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| 4D. 데이터, Lua, 텍스트 | 태그된 DB 조각, 린트 통과(`char_class_pattern` 포함), 격리된 `loadstring+pcall`, `svchunk`, `.cuf` 글리프 확인 | [`twkit.lua`](../../twkit/lua/README.md), [`twkit.db.step_gate`](../../twkit/db/step_gate.py) |
| 5. 통합과 패키징 | 단일 작성자 통합, 단조 `SHA256SUMS`·DLL 해시 잠금, 따옴표 안전 VDF, PS 5.1/Batch 설치 스크립트 통과 | [`twkit.release`](../../twkit/release/README.md), [`tools/pack_type_gate.py`](../../tools/pack_type_gate.py) |
| 6. L0–L6 테스트와 릴리스 | L0–L3 오프라인 통과, L4–L5 인게임 비교 + 32비트 `< 3,100 MB` 재로드 내구 시험, L6 리뷰, 4방향 `verify-readback` | [`tests/`](../../tests), [`tools/watchdog/`](../../tools/watchdog), [`07-release-checklist.md`](../../templates/07-release-checklist.md) |

이 모든 것의 바탕이 되는 일곱 가지 원칙은 [01장](../handbook/01-lifecycle.md)에, 대규모 캠페인 차세대 아키텍처는 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)에 정리되어 있습니다.

## 큰 모드가 모두 부딪히는 다섯 가지 문제

### 1. 긴 캠페인은 자기 상태를 잊는다

`cm:set_saved_value()`는 모든 값을 **하나의 문자열**에 넣고, 세이브는 그 길이를 16비트로 저장합니다. 모드의 상태가 65,535바이트를 넘으면, 세이브를 불러올 때 스크립트 메커니즘이 전부 초기화됩니다. 오류는 나지 않습니다. 플레이어는 70턴쯤부터 모드가 동작하지 않는다고 보고할 뿐입니다.

[`twkit/lua/savestate/svchunk.lua`](../../twkit/lua/savestate)는 그 문자열을 최대 30 KB 조각으로 나누어 저장하고, 불러올 때 다시 합칩니다. 옛 세이브도 그대로 불러옵니다. 조각 하나가 손상되어도 해석에 성공한 내용은 모두 남습니다. [`svprune.lua`](../../twkit/lua/savestate/svprune.lua)는 캐릭터가 죽은 뒤에도 캐릭터별 키가 계속 쌓이는 것을 막습니다.

```lua
local svchunk = require("svchunk")
svchunk.install(cm, { prefix = "mymod_sv_", log = out })
```

CI 테스트는 먼저 16비트 필드처럼 길이가 한 바퀴 돌아 버리는 모의 campaign manager로 **버그를 재현**합니다. 그런 다음 110 KB의 상태가 저장과 불러오기를 거쳐 살아남는 것을 보여 줍니다.

### 2. 스크립트 오류 하나가 모든 메커니즘을 끌어내린다

모든 캠페인 스크립트는 하나의 Lua 상태를 공유하므로, 로드 시점의 오류 하나가 파일 전체를 멈출 수 있습니다. [`twkit/lua/bundle.py`](../../twkit/lua/bundle.py)는 각 메커니즘을 저마다의 `loadstring` + `pcall`로 감쌉니다. 고장 난 모듈은 로그를 한 줄 남길 뿐이고 나머지는 계속 실행됩니다. 기능 스위치를 끄면 출력이 **바이트 단위로 같아지므로**, 환경 변수 하나를 바꿔 가며 퇴행을 이분 탐색할 수 있습니다.

```bash
python -m twkit.lua.bundle mechanics.json -o campaign/mymod_mechanics.lua
# BUNDLE_DONE 3f9a1c2e campaign/mymod_mechanics.lua (48210 bytes)
```

### 3. 조용히 실패하는 엔진 호출과 바이너리 UI 결함

`pcall`이 true를 돌려준다고 해서 증명되는 것은 없습니다. 엔진이 호출을 무시하거나, ATTILA 내장 Lua가 `%w`, `%d`, `[...]` 같은 문자 클래스 패턴에서 표준 Lua와 다르게 동작할 수 있습니다. 바이너리 UI 레이아웃(`ui/...`) 역시 복제한 노드에 중복 `uid`나 끊어진 `image_use`가 남거나 9슬라이스 정사각형 모서리가 넓게 늘어날 때 소리 없이 깨집니다. [`twkit/lua/lint.py`](../../twkit/lua/lint.py)와 [`twkit/ui/uic.py`](../../twkit/ui/uic.py)는 게임 실행 전에 오프라인에서 이를 잡아냅니다([03장](../handbook/03-campaign-scripting.md), [09장](../handbook/09-units-ui-art.md) 참고).

### 4. 베이스라인을 되돌리는 빌드 단계와 창작마당 핫픽스

두 단계가 같은 테이블을 수정하거나 긴급 핫픽스가 이전 폴더를 기준으로 패키징되면 기존 수정 사항이 조용히 증발합니다. [`twkit/db/step_gate.py`](../../twkit/db/step_gate.py)는 추가 전용 "팩 인, 팩 아웃" 계약을 강제하며, [`twkit/release/workshop.py`](../../twkit/release/workshop.py)는 불필요한 파일 차단, 베이스라인·DLL 해시 단조 잠금(`--base-sums` / `--lock-hash`), 따옴표 손상 없는 4필드 VDF 생성, 업로드 후 4방향 온라인 검증을 수행합니다.

```bash
twkit step-gate base.pack out.pack --tag zz_mymod_int_factions --key-prefix mymod_fact_ --ref-pack "<game>/data/data.pack"
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS --lock-hash auh_tick.dll=f58694b86ef397d3
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt --changelog-html cl.html --anon-html anon.html
```

### 5. 아트와 로직이 어긋나거나 32비트 메모리를 넘기는 대형 지도

캠페인 지도는 아트 레이어 아래에 로직 파일들을 두며, 전체가 32비트 Windows 프로세스(`< 3,100 MB` 안전 가상 메모리 한계) 안에서 로드됩니다. 둘이 어긋나거나 `terrain.tile_list` 문자열 인덱스가 재정렬되거나 `lf_sea_height_map.dds` 밉맵이 누수되면 절벽 위를 걷거나 재로드 중 튕김이 발생합니다. 아래 지도 파이프라인은 9개의 검출기로 아트, 로직, 메모리 예산을 함께 검증합니다.

## 사례 연구: 천하대동

*천하대동(天下大同 / All Under Heaven)*은 **Total War: ATTILA**용 무료 대형 역사 모드입니다. 서기 395년 캠페인 지도에 트란스옥시아나와 타림 분지부터 한반도와 일본 열도까지 동아시아·중앙아시아 전역을 추가하며, 새 속주, 강, 산맥, 관문, 만리장성, 무손실 ESF 천도·국성 시스템, 141곡의 역사 사운드트랙을 담고 있습니다.

> **라이브 모드 플레이하기:**
> - **Steam 창작마당 (Windows 체크만으로 실행 `1.0.5E B14g`)**: [메인 모드 (`3854234806`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3854234806) · [사운드트랙 (`3857589706`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857589706) · [영어 팩 (`3857095570`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3857095570) · [2배 병력 팩 (`3858940794`)](https://steamcommunity.com/sharedfiles/filedetails/?id=3858940794)
> - **macOS 릴리스**: [all-under-heaven-release](https://github.com/chrislitality-svg/all-under-heaven-release/releases)
> - **로드맵 및 커뮤니티**: [huyicun.cloud/theword](https://www.huyicun.cloud/theword/) · [Discord](https://discord.gg/A76Hmd9Fz)

| 구성 | 역할 | 위치 |
|---|---|---|
| **포맷 컴파일러** | `map.hex`, `map_data.esf`, `pathfinding.ppd`, `hlp_data.esf`, `borders.pbd`, `trade_routes.ptd`, lookup TGA, `dynamic_resources.esf` 읽기·쓰기·재생성. 정식판과 바이트 단위 왕복 일치. | [`pytools/`](../../pytools), [`s0/tools/maphex.py`](../../s0/tools/maphex.py), [`ref/esf_v2.py`](../../ref/esf_v2.py) |
| **팩 및 UI 도구** | PFH4/PFH5 `.pack` 읽기·쓰기, 바이너리 UIC 파서·클론·린터, 팩 유형 게이트, RPFM 서버 연동. | [`twkit/ui/`](../../twkit/ui), [`tools/pack.py`](../../tools/pack.py), [`tools/rpfm_mcp.py`](../../tools/rpfm_mcp.py) |
| **지형 파이프라인 v2** | 높이 → 파생 레이어 → 물 → 도로와 강 → 숲·지표·눈·바다 → 단 한 번의 로직 재생성. 모든 단계는 결정적. | [`out/codex_tasks/terrain_v2/`](../../out/codex_tasks/terrain_v2) |
| **mapcheck** | 지도 결함 검출기 9종(D1–D9). 같은 지도에서 손대지 않은 바닐라 서쪽에서 0점이 나오도록 보정. | [`tools/mapcheck/`](../../tools/mapcheck) |
| **해안·호수 도우미** | 해안선, 굽은 호수 타일, 알파 호수(layer-7 청크 `<= 26×22` 제한), 바다 밉맵 누수 방지, 팩 마무리. | [`tools/map11lib/`](../../tools/map11lib) |
| **엔진 패치 및 ESF 워커 (Windows)** | `auh_tick.dll` (`1.0.5E B14g` / `1.0-cg-tdb7d`, **58개 패치 지점 / 44개 검증 지점**): 프런트엔드 Lua가 창작마당 폴더에서 로드하는 "체크만으로 실행" 확장 지도 인메모리 패치, 널 포인터 충돌 가드(`CW1`/`CW2`/`ARC`), 그리고 `auh_esf_run` 무손실 Win32 ESF 천도·황실 성씨 패치 워커. 바이트 단위 재현 빌드(`f58694b8...`). | [`tools/auh_tick/`](../../tools/auh_tick), [`tools/winmm_proxy/`](../../tools/winmm_proxy) |

<p align="center"><img src="../diagrams/pipeline.svg" alt="파이프라인 개요: 입력, 로직 레이어, 지형 v2 슬롯, 게이트, 릴리스 경로" width="100%"></p>

### 지도 파이프라인의 작동 방식

#### 1. 바닐라가 곧 자(尺)다

우리 지도의 서쪽 절반은 **출시된 게임과 바이트 단위로 같습니다**. 모든 지도 검출기는 이 절반에서 0점이 나오도록 조정되어 있습니다. 바닐라 쪽을 문제라고 표시하는 검출기는 틀린 것이며, 이때는 가짜 통과를 내보내는 대신 `WEST_FAIL`로 실행이 실패합니다. 생성한 동쪽은 바닐라 서쪽과 같은 점수를 받아야 합니다. *육지 타일 1000개당 나무 수*, *위도별 설선*, *산 데칼 간격*, *해안에서의 거리에 따른 바다 색* 같은 값은 **바닐라에서 측정한** 뒤 그대로 재현합니다. 짐작으로 정한 값은 하나도 없습니다.

<p align="center"><img src="../images/ruler.jpg" alt="자와 컴퍼스로 바닐라 쪽과 새 쪽으로 나뉜 지도를 재는 모습" width="80%"></p>

#### 2. 팩이 들어가고 팩이 나온다, 결정적으로

```text
heights_derive_step.py BASE.pack HEIGHTS.npy OUT.pack
  Deterministic: no clock, no unseeded randomness; same inputs -> byte-identical OUT (run twice, compare sha).
  Members written: lf_height_map.dds, lf_height_map_lq.dds, lf_normal.dds, terrain.tile_list ...
  (everything else is copied byte for byte, member order and timestamps kept)
```

각 단계는 바꿔도 되는 멤버를 나열하며 게이트(`G1 MEMBERS`)가 그 밖의 불변성을 증명합니다. 입력은 `SHA256SUMS_*` 매니페스트로 고정하고, `terrain.tile_list` 같은 문자열 테이블은 인덱스 밀림을 막기 위해 엄격히 `append-only`로 유지합니다. 버그가 생기면 어느 단계든 꺼서 **이분 탐색**할 수 있습니다.

#### 3. 골짜기가 먼저, 산은 그 사이에

높이 필드는 **골짜기 뼈대**에서 자라납니다. 강과 도로를 먼저 배치하고, 그 사이에 산맥을 올립니다. 모든 강은 바닐라에서 측정한 골짜기 단면으로 엄격하게 내리막 방향으로 깎습니다. 마을 터와 불가사의 기초는 정확히 고정합니다. 로직과 아트는 보조를 맞춥니다. 통행 불가 육각 칸은 산처럼 보이고, 통행 가능한 칸은 그렇지 않습니다(검출기 D6, *오해를 부르는 지형*).

```mermaid
flowchart LR
    A[설계 테이블<br/>강 · 도로 · 관문] --> B[골짜기 뼈대]
    B --> C[골짜기 사이의 산맥<br/>매끄러운 최댓값 기슭, 부드러운 능선]
    C --> D[강을 내리막으로 깎기<br/>바닐라 골짜기 단면]
    D --> E[마을, 불가사의,<br/>호수 분지 고정]
    E --> F[노멀, LQ, CHMF 도출,<br/>새 능선에 산 데칼]
    F --> G{mapcheck D1–D9<br/>대 바닐라 서쪽}
    G -- NOT_WORSE --> H[다음 슬롯]
    G -- WORSE --> X[단계를 되돌리고 보고]
```

#### 4. 로직 재생성은 열 번이 아니라 한 번

물, 여울, 도로, 능선은 모두 로직 육각 칸을 고칩니다. 이 단계들은 **마스크**만 씁니다. 마지막에 단 하나의 `logic_regen_step.py`가 `pathfinding.ppd`, `map_data.esf`, AI의 상위 경로 탐색기를 한 번에 다시 만듭니다. 예전에는 각 단계가 따로 로직을 재생성해 서로 덮어썼고, 그 때문에 충돌과 오래된 경로 데이터가 이어졌습니다. 이 방식으로 그것이 끝났습니다.

#### 5. 도로는 그래프 문제

`road_logic.py`는 도로 가장자리 마스크를 읽어 짝이 맞는 가장자리만 남깁니다. 막다른 곁가지를 쳐내고 중복된 연결을 없앤 뒤, 땅덩어리별로 모든 마을 그룹을 다중 출발점 다익스트라로 잇습니다. 비용은 경사이고, 기존 도로 근처(평행한 중복을 피하기 위해)와 타 세력 마을 근처에는 벌점을 더합니다. 큰 강은 바다로 취급하며, 도로는 여울에서만 강을 건넙니다. `plan_rivers.py`는 작은 강을 **바닐라 2×2 강 조각으로 이루어진 내리막 트리**로 만듭니다. 로직 육각 칸 하나에 조각 하나이고, 포트는 육각형의 방향을 향합니다.

#### 6. 눈으로 보기 전에 게이트

<p align="center"><img src="../images/gates.jpg" alt="성문에서 수문장이 지도 두루마리를 검사하는 모습" width="80%"></p>

| 검출기 | 잡아내는 것 | 바닐라 보정 |
|---|---|---|
| D1 | 사막이나 아열대 지면 위의 눈 | 서쪽 사막: 눈 군집 0 |
| D2 | 들쭉날쭉하거나 계단 모양인 해안선 | 서쪽 해안 프로파일 |
| D3 | 산과 강둑 바깥의 가파른 경사 | 서쪽 56° 초과 군집 |
| D4 | 조각: 외딴 언덕, 작은 섬, 물웅덩이 | 서쪽 개수 |
| D5 | 떠 있거나 묻힌 소품, 길 잃은 성벽 조각 | 서쪽 설치 면적 여유 |
| D6 | 통행 불가인데 평평함, 통행 가능한데 고산 | 로직 구분별 서쪽 기복 |
| D7 | 선명하게 보이는 가장자리(모든 것은 부드럽게 이어져야 함) | 서쪽 가장자리 선명도 |
| D8 | 그려진 물과 로직 물이 다른 호수 분지 | 서쪽 호수 |
| D9 | 물과 데칼의 z-fighting, 검은 강 띠 | 서쪽 겹침 |

그다음 `compare.py`가 후보를 기준과 23개 수치로 비교합니다. 판정은 `MAPCHECK_VS_BASE NOT_WORSE` 또는 `WORSE`입니다. 이 수치들은 걸러 내는 용도일 뿐입니다. 최종 심판은 사람이며, 플레이어의 카메라로 게임을 바닐라와 나란히 놓고 봅니다.

#### 7. Single-Writer Map-Reduce AI 스웜 워크플로

<p align="center"><img src="../images/collab.jpg" alt="지도 탁자 앞에서 지도 장인이 기계 서기들을 지휘하는 모습" width="80%"></p>

두 에이전트가 `.pack`, `.esf`, `.dds` 바이너리를 동시에 수정하면 멀티 에이전트 작업은 반드시 깨집니다. 우리의 워크플로는 **병렬 읽기 전용 탐색(Map)**과 **단일 작성자 4배턴 직렬 통합(Reduce)**을 엄격히 분리합니다([`templates/08-swarm-baton-spec.md`](../../templates/08-swarm-baton-spec.md) 및 [10장](../handbook/10-working-with-ai-agents.md) 참고).

```mermaid
sequenceDiagram
    participant H as 개발자
    participant P as 설계 및 감사 총괄
    participant S as 병렬 읽기 전용 스웜
    participant W as 단일 작성자 통합 파이프라인 (Baton 1–4)
    H->>P: 목표 + 미적 기준 (바닐라 품질, 충돌 제로)
    P->>S: 병렬 읽기 감사 (바닐라 기준 측정, 좌표 추출, 사료 검증, UI/DB 비교)
    S-->>P: 구조화된 JSON/CSV 표 + 고정 SHA-256 베이스라인
    P->>W: 4배턴 명세서: 허용 멤버, 32비트 메모리 예산, 롤백 기준선
    W->>W: Baton 1 (지형/로직) -> Baton 2 (소품/식생) -> Baton 3 (잠금) -> Baton 4 (내구 시험)
    W-->>P: mapcheck + twkit 게이트 + REPORT + 단조 SHA256SUMS
    P->>H: diff 및 인게임 화면 감사 후 배포 또는 깔끔한 롤백
```

`out/codex_tasks/` 아래 폴더 이름은 초기 작업 지시서에서 유래했으며, 고정된 매니페스트와 Python import가 참조하므로 그대로 유지합니다.

## 오픈 소스, 겸손한 창작, 그리고 Submod 환영

> *"오만은 창작의 원죄입니다. 어느 한 팀의 생각만으로 완벽에 이를 수 없음을 잘 알기에, 모든 의견과 비판을 늘 겸손히 경청합니다. 문을 걸어 잠그고 만들기보다 Total War: ATTILA 모딩 커뮤니티에 백화가 만발하여 모든 플레이어가 진정으로 좋아하는 모드를 즐길 수 있기를 바랍니다."*

- **도구와 시행착오를 모두에게 공개합니다**: 바이너리 파서, UI 정적 린터, 창작마당 배포 검증기, 32비트 엔진 충돌 부검까지 범용화할 수 있는 모든 도구와 지식을 이곳에 공개하여 다음 제작자들이 같은 함정에서 몇 주씩 헤매지 않도록 합니다.
- **Submod 제작에 사전 허가는 전혀 필요하지 않습니다**: *천하대동*을 기반으로 밸런스 개편, 시나리오 확장, 유닛 팩, 번역, 신규 시스템 등 어떤 Submod든 자유롭게 제작하고 배포하세요. **사전 승인은 필요 없으며, 기반 모드 출처만 밝혀 주시면 됩니다**. 충돌 없는 확장 규칙은 [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md)에 안내되어 있습니다.

## 빠른 시작

```bash
git clone https://github.com/chrislitality-svg/total-war-attila-map-mod-toolkit.git
cd total-war-attila-map-mod-toolkit
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements-dev.txt
pip install --no-deps -e .               # `twkit` CLI (v0.4.0) 설치
pytest                                   # 합성 픽스처 기반 386개 테스트 (게임 본편 불필요)
luajit tests/lua/test_savestate.lua      # Lua 세이브 상태 테스트 (모든 Lua 5.1 호환)
```

자신의 모드 수명 주기 전체에 걸쳐 `twkit` 엔지니어링 게이트를 실행하세요.

```bash
twkit pack info "<path to>/data.pack"
twkit source-gate design/ --required-cols id,name,source --id-col id --ban-list design/ban.txt
twkit lua-lint path/to/campaign/scripts
twkit lua-bundle mechanics.json -o campaign/mymod_mechanics.lua
twkit uic tree path/to/mod.pack --member "ui/campaign ui/settlement_panel" --depth 3
twkit uic lint path/to/mod.pack --fail-on warning
twkit step-gate before.pack after.pack --tag zz_mymod_int_units
twkit pack-check dist/ --require-type movie
twkit pins create dist/ -o dist/SHA256SUMS --base-dir dist && twkit pins verify dist/SHA256SUMS --strict-extra dist
twkit ps-gate dist/installers/
twkit workshop preflight dist/Tick_item --sums dist/SHA256SUMS --base-sums prev/SHA256SUMS
twkit workshop vdf --appid 325610 --item-id 3854234806 --content-dir dist/Tick_item --changenote-file note.txt -o item.vdf
twkit workshop verify-readback --before before.json --after after.json --local-bytes 1534298112 --changenote note.txt
```

직접 빌드한 캠페인 지도 팩에 지도 게이트를 실행하세요.

```bash
python3 tools/mapcheck/mapcheck.py --x my_map.pack --out runs/mine
python3 tools/mapcheck/compare.py runs/mine/mapcheck.json runs/base/mapcheck.json
```

지형 파이프라인 전체를 돌리려면 자신의 게임에서 추출한 입력(바닐라 지형, 기본 지도 팩)을 `SHA256SUMS_*` 매니페스트가 기대하는 위치에 두어야 합니다. 스크립트는 저장소 루트를 스스로 찾습니다. 다른 곳을 가리키려면 `AUH_ROOT`를 설정하고, `data.pack`이 기본 Steam 위치에 없다면 `ATTILA_DATA_PACK`을 설정하세요.

## 다른 Total War 타이틀에서 쓰기

| 구성 요소 | 이식성 |
|---|---|
| 핸드북 원칙(00, 01, 05–10장), `docs/NEXT_GEN_ARCHITECTURE.md`, `templates/` | 모든 게임의 모드 |
| `twkit pack`, `twkit pack-check`, `twkit step-gate` | 암호화되지 않은 모든 PFH4/PFH5 팩(`--font`는 ATTILA의 `.cuf` 레이아웃) |
| `twkit uic` (`tree`, `roundtrip`, `lint`) | Warscape 바이너리 UI 레이아웃(`Version077..097`, ATTILA·Rome II 세대) |
| `twkit workshop` (`vdf`, `preflight`, `verify-readback`) | SteamCMD로 업로드·관리하는 모든 Steam 창작마당 모드 |
| `twkit source-gate`, `twkit pins`, `twkit ps-gate` | 모든 모드(CSV/TSV/`.loc`/텍스트 감사, `SHA256SUMS`, Windows PS 5.1/Batch 설치 스크립트) |
| `twkit lua-bundle` | 캠페인 Lua가 있는 모든 타이틀(`loadstring` + `pcall`은 표준 Lua 5.1) |
| `twkit lua-lint` | 모든 타이틀(`missing_api`와 `char_class_pattern`은 ATTILA 기준, 타이틀별 설정 가능) |
| `twkit/lua/savestate` | campaign manager가 `cm.saved_values`를 하나의 문자열로 보관하는 타이틀. 먼저 테스트를 실행하세요 |
| 캠페인 지도 컴파일러, 지형 파이프라인, `tools/auh_tick/` | ATTILA (`auh_tick.dll`은 32비트 Windows Steam판 `Attila.exe` `v1.6.0 build 9772.1675986` 대상) |

## 저장소 구성

```text
docs/handbook/    Total War 모드 엔지니어링 핸드북 (11개 장, 약 220개 함정 항목)
docs/             ARCHITECTURE.md, DESIGN_PRINCIPLES.md, NEXT_GEN_ARCHITECTURE.md, 다이어그램, 다국어 번역
twkit/            설치형 CLI 및 라이브러리 (v0.4.0): pack, ui/uic, design/, lua/, db/, release/workshop
templates/        1–6단계 템플릿 및 08-swarm-baton-spec.md (4배턴 명세)
skills/           이식 가능한 Agent Skill (total-war-mod-engineering)
AGENTS.md         AI 코딩 도우미 가드레일 및 검증 명령어
tools/auh_tick/   1.0.5E B14g Windows 체크 실행 엔진 패치 (58개 지점) + 무손실 ESF 워커
tools/            pack I/O, mapcheck 게이트 (D1–D9), map11lib 해안 도구, RPFM 브리지, watchdog/
pytools/          T1–T4 포맷 컴파일러, hexbuild, HLP, 동적 자원, build_mod 오케스트레이터
s0/tools/         map.hex 읽기·쓰기
ref/              ESF 리더 (CA의 LEB128 변형 및 노드 트리)
out/codex_tasks/  terrain v2 단계 및 라이브러리 (초기 작업 지시서 경로, 매니페스트가 참조)
out/build/        단계 공통 라이브러리 (타일, 노멀, 나무, 마커, 기하)
tests/            합성 픽스처 기반 386개 pytest 스위트 + tests/lua/ LuaJIT 테스트
```

<p align="center"><img src="../diagrams/grids.svg" alt="하나의 전역 지도가 가진 네 가지 좌표 격자" width="100%"></p>

자세한 내용: [docs/ARCHITECTURE.md](../ARCHITECTURE.md) · [docs/NEXT_GEN_ARCHITECTURE.md](../NEXT_GEN_ARCHITECTURE.md) · [docs/DESIGN_PRINCIPLES.md](../DESIGN_PRINCIPLES.md) · [CHANGELOG.md](../../CHANGELOG.md)

## 한계 — 꼭 읽어 주세요

- **`twkit/`과 `tools/auh_tick/`은 깔끔하게 분리된 독립 구성 요소입니다.** `twkit`은 문서화되어 있고 386개의 합성 단위 테스트로 검증되며, `tools/auh_tick/`은 `i686-w64-mingw32-gcc`로 바이트 단위 재현 빌드가 가능합니다. 반면 Python 지도 파이프라인(`out/codex_tasks/`)은 실전 개발 중 작성된 연구용 코드로 일부 중국어 주석과 매니페스트가 고정한 라운드 접미사(`_r4`, `_d10`)를 포함합니다.
- **지도 상수는 우리 지도의 것입니다.** 지도는 `2040×880` 육각 칸이고, 동아시아·중앙아시아 확장 구역은 육각 칸 `940`열에서 시작합니다. 방법은 일반적이지만, 숫자는 고유합니다.
- **ATTILA의 Windows 및 macOS 양쪽에서 실서비스 검증을 마쳤습니다.** *천하대동*은 현재 32비트 Windows Steam 빌드(창작마당 `1.0.5E B14g`)와 Feral macOS 빌드 모두에서 정식 구동 중입니다. 핸드북의 모든 항목에는 적용 범위가 적혀 있으니 "다른 타이틀에서도 같을 것"은 검증할 가설로 다루세요.
- 지형 파이프라인은 정품 게임에서 직접 추출한 입력 없이는 처음부터 끝까지 실행할 수 없으며, 해당 게임 데이터는 배포하지 않습니다.
- 모드 고유의 역사 DB 테이블, 아트, 서사 텍스트는 여기에 없습니다. `twkit`에는 어떤 모드에서도 쓸 수 있는 범용 엔지니어링 도구만 담았습니다.

## 기여하기

풀 리퀘스트를 환영하며, 같은 형식(증상, 원인, 해결, 확인, 적용 범위)의 새 핸드북 항목도 환영합니다. [CONTRIBUTING.md](../../CONTRIBUTING.md)를 읽어 주세요. 요약하면, PR 하나에 변경 하나, 테스트 통과, 지도 단계는 결정적이어야 하고 게이트 출력을 함께 제출, 게임 데이터는 넣지 않기입니다.

## 크레디트

- [CampaignMapToolkit / CAIME](https://github.com/TW-Campaign-Map-Modding-Team/CampaignMapToolkit). 우리의 T2–T4 도구는 그 익스포터를 Python으로 옮긴 것입니다. [NOTICE](../../NOTICE)를 참고하세요.
- [RPFM](https://github.com/Frodo45127/rpfm) (MIT). 팩과 데이터베이스 작업, 그리고 HLP 레이아웃 교차 확인에 사용했습니다.
- [etwng](https://github.com/taw/etwng) (MIT, Tomasz Wegrzanowski; UI 포맷 분석 크레디트: taw, alpaca, Cpecific). `ui2xml`/`xml2ui` 명세가 `twkit/ui/uic.py` 구현에 참고가 되었습니다. [NOTICE](../../NOTICE)를 참고하세요.
- Total War: ATTILA의 Creative Assembly와 Feral Interactive. 이 프로젝트는 비공식 팬 프로젝트이며, 두 회사와 제휴하거나 승인받지 않았습니다.

## 라이선스

[LICENSE](../../LICENSE) / [NOTICE](../../NOTICE)를 참고하세요.

## 연락처

메인테이너: **harrypotermac@gmail.com**. 보안 보고는 공개 이슈가 아니라 이메일로 보내 주세요([SECURITY.md](../../SECURITY.md) 참고).
