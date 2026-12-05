# VisiFlo – Wi-Fi 기반 강의실 혼잡도 모니터링 시스템

> 팀 프로젝트 (4인) · 2022.03–2022.11  
> 담당 역할: 팀장 / Backend 개발

## 1. 프로젝트 소개
![image](doc/images/_graph.png)

![image](doc/images/_heatpmap.png)

VisiFlo는 **VISIT(방문자) + FLOW(흐름)** 의 합성어로, Wi-Fi 신호를 활용해 강의실 주변의 방문 흐름과 혼잡도 변화를 확인하는 모니터링 시스템입니다.

코로나19 시기 위치 데이터의 활용 가능성에 주목해 기획했으며, 교내 강의실 4곳에 ESP8266 장치를 설치하고 Wi-Fi Probe Request 기반 데이터를 수집했습니다. 수집 데이터는 MQTT를 통해 서버로 전달하고, Python으로 수신 및 파싱하여 MySQL에 저장했습니다. 이후 SQL 기반으로 데이터를 정제하고 Node-RED 대시보드에서 강의실별 혼잡도 추이와 평면도 히트맵을 시각화했습니다.

※ Wi-Fi Probe Request 기반 수집값은 실제 사람 수와 동일하지 않습니다. MAC 주소 무작위화, 기기별 Wi-Fi 설정, 신호 세기 및 수집 누락 등의 영향을 받으므로 본 프로젝트에서는 절대 인원수가 아닌 **상대적인 혼잡도 추정 및 변화 관찰**을 목표로 했습니다.


## 2. 주요 기능

- ESP8266 기반 Wi-Fi Probe Request 수집
- MQTT Broker를 통한 센서 데이터 전송
- Python Subscriber에서 MQTT 메시지 수신 및 JSON 파싱
- MySQL 원본 데이터 저장
- SQL 쿼리를 이용한 중복 데이터 정제 및 10분마다 시간 단위 집계
- Node-RED 대시보드에서 시간대별 혼잡도 차트 및 강의실 평면도 히트맵 제공


## 3. 시스템 아키텍처 및 데이터 흐름

```text
[강의실별 ESP8266 장치]
          |
          | Wi-Fi Probe Request 관찰
          v
      [MQTT Broker]
          |
          | MQTT Topic: Sniffer
          v
 [Python Subscriber: mosquitto.py]
          |
          | JSON 파싱 및 INSERT
          v
      [MySQL: ESP]
          |
          | SQL 정제 / 시간 단위 집계
          v
   [집계 데이터 테이블]
          |
          v
 [Node-RED Dashboard]
   - 강의실별 혼잡도 차트
   - 시간대별 변화 추이
   - 강의실 평면도 히트맵
```
### 동작 흐름
![image](doc/images/_process.png)

### 데이터 메시지 예시

ESP8266에서 MQTT로 전송하는 JSON의 주요 필드는 다음과 같습니다.

| 필드 | 의미 |
|---|---|
| `Seq` | 데이터 수집 시각 |
| `Node` | 데이터를 수집한 ESP8266 장치 식별자 |
| `MAC` | 관찰된 단말의 MAC 주소 |
| `RSSI` | 수신 신호 세기 |
| `Last` | 해당 단말이 마지막으로 관찰된 시각 |


## 4. 담당 역할 및 기여

### 프로젝트 기획 및 관리
- 프로젝트 주제 선정 및 전체 방향 기획
- 팀 일정 관리 및 역할 분배
- 팀장으로서 진행 상황 점검 및 결과물 통합

### Backend 개발
- Python 기반 MQTT Broker 연동 및 메시지 수신
- 수신 데이터 JSON 파싱
- MySQL 데이터베이스 연동 및 원본 데이터 저장
- SQL 쿼리를 이용한 중복 데이터 정제 및 시간 단위 집계 로직 구현

### 데이터 정제 및 분석
- RSSI 및 수집 시각을 활용한 데이터 정리
- 중복 데이터 처리 로직 개선
- MAC Address Randomization으로 인한 기기 식별 한계를 확인하고 분석 결과 해석 시 고려

### JSP 중간 검증
- JSP와 Java DAO를 이용해 MySQL 조회 결과를 웹 페이지에서 확인
- 데이터가 DB에서 정상적으로 조회되어 웹 화면에 전달되는지 확인하기 위한 테스트용 리스트 페이지 구현
- **JSP는 최종 대시보드가 아니며, 데이터 조회·연동을 검증하기 위한 중간 단계의 테스트 코드**입니다.

<!--### 최종 시각화
- 최종 대시보드는 Node-RED로 구현
- 시간대별 혼잡도 추이 및 강의실 평면도 히트맵 시각화
- Node-RED 플로우 및 대시보드 소스는 현재 공개 저장소에 포함되어 있지 않습니다.-->


## 5. 기술 스택

| 구분 | 기술 |
|---|---|
| Hardware | ESP8266 |
| Communication | MQTT |
| Data Format | JSON |
| Backend | Python |
| Database | MySQL |
| Intermediate Web Test | JSP, Java |
| Dashboard / Visualization | Node-RED |


## 6. 트러블슈팅 및 개선 경험

| 문제 상황 | 원인 및 제약 | 대응 | 결과 |
|---|---|---|---|
| 중복 데이터 발생 | 쿼리 설계상 중복 데이터가 제거되지 않는 문제 | RSSI 최댓값 기준 처리, 서브쿼리 및 `ROW_NUMBER()` 등을 적용해 중복 처리 로직 개선, 쿼리 최적화 | 중복 데이터 제거 성공 |
| MAC 주소 무작위화 | 스마트폰의 MAC Address Randomization으로 동일 사용자가 다른 기기로 관찰되는 것처럼 보일 수 있음 | 절대 인원수 추정의 한계로 정의하고 상대적 혼잡도 비교 중심으로 해석 | 상대적 혼잡도 분석으로 영향 최소화 |
| 실시간 처리 성능 제약 | 개발 기간과 대용량 데이터 처리 경험의 한계 | CSV 기반으로 데이터를 수집·검증한 뒤 대시보드 연동 시범 서비스를 구성 | CSV기반 시범 서비스 성공, 추후 실시간 처리 확장 계획|
| MQTT 연결 실패 | 테스트 네트워크의 방화벽 및 통신 환경 제약 | 테스트 환경의 방화벽 설정을 점검하고 연결 확인 | 접속 및 연결 성공 |
| 특정 강의실 데이터 누락 | ESP8266 또는 Wi-Fi 설치 환경의 영향 가능성 | 하드웨어 재점검 후 강의실 내 장치 재설치 및 수집 상태 확인 | 데이터 수집 정상화 |


## 7. 저장소 구성

```text
visiflo/
├── README.md
├── .gitignore
├── .env.example
├── mosquitto.py
├── visiflo.sql
├── visiflo_jsp/
│   ├── list.jsp
│   ├── main.jsp
│   ├── visifloDao.java
│   ├── visifloDo.java
│   └── README.md
└── wifi_sniffer/
    ├── WiFi_Sniffer.ino
    ├── functions.h
    ├── mqtt.h
    ├── NTPClient.ino
    ├── structures.h
    ├── credentials.example.h
    └── README.md
```

<!-- ## 8. 실행 전 준비 사항

이 저장소는 2022년 팀 프로젝트의 일부 소스 코드입니다. 실제 장비, MQTT Broker, MySQL 서버 및 Node-RED 플로우가 별도로 필요합니다. Node-RED 대시보드 구현 파일은 이 저장소에 포함되어 있지 않습니다.

### Python 수신 서버

필요 패키지 예시:

```bash
pip install paho-mqtt pymysql
```

환경변수를 설정한 뒤 실행합니다. `.env.example`은 설정 항목을 보여주는 예시이며, Python이 이 파일을 자동으로 읽는 것은 아닙니다. 운영체제 환경변수 또는 별도의 로컬 설정 로더를 통해 값을 제공해야 합니다.

```bash
python mosquitto.py
```

### ESP8266

1. `wifi_sniffer/credentials.example.h`를 같은 폴더의 `credentials.h`로 복사합니다.
2. `credentials.h`에 테스트용 Wi-Fi 및 MQTT 접속 정보를 입력합니다.
3. Arduino IDE에서 ESP8266 보드 및 필요한 라이브러리를 설치합니다.
4. 본인 소유 또는 명시적으로 허가받은 테스트 네트워크에서만 실험합니다.

`credentials.h`는 `.gitignore`에 등록되어 있으므로 Git에 추가하지 마세요.

### JSP 중간 검증 코드

`visiflo_jsp`는 JSP에서 DB 조회 결과를 표시하는 중간 검증용 코드입니다. 실행하려면 호환되는 Java, JSP 컨테이너(예: Tomcat), MySQL JDBC 드라이버 및 데이터베이스 설정이 필요합니다. DAO의 직접 JDBC 연결 경로를 사용할 경우 다음 환경변수를 설정해야 합니다.

- `VISIFLO_DB_URL`
- `VISIFLO_DB_USER`
- `VISIFLO_DB_PASSWORD`

기존 프로젝트의 커넥션 풀 설정을 사용하는 경우에는 서버의 JNDI 리소스 설정도 별도로 필요합니다. -->

## 8. 보안 및 개인정보 유의사항

- 실제 Wi-Fi 비밀번호, MQTT 계정, DB 계정 및 비밀번호는 커밋하지 않습니다.
- 실제 수집 로그, MAC 주소, 개인 또는 기관을 식별할 수 있는 데이터는 공개하지 않습니다.
- 예시 설정 파일에는 실제 접속 정보를 입력하지 않습니다.
- Wi-Fi 신호 수집은 관련 법령과 장소의 정책을 확인하고, 허가된 환경에서만 수행해야 합니다.


## 9. 참고 및 라이선스

ESP8266 스니퍼 코드에는 Andreas Spiess의 2017년 코드에 대한 MIT 라이선스 고지와 Ray Burnette의 프로젝트 참조가 포함되어 있습니다. 원본 저작권 및 라이선스 고지를 유지했습니다. 함께 참고한 다른 코드의 라이선스는 공개·재배포 전에 각 원본 저장소에서 별도로 확인해야 합니다.
