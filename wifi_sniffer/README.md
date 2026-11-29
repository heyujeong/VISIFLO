# ESP8266 Wi-Fi Sniffer

`WiFi_Sniffer.ino`와 헤더 파일은 ESP8266에서 Wi-Fi Probe Request 관련 정보를 관찰하고 MQTT로 전송하는 펌웨어 코드입니다.

## 설정
1. `credentials.example.h`를 `credentials.h`로 복사합니다.
2. 테스트용 Wi-Fi SSID/비밀번호, MQTT Broker 주소 및 MQTT 계정을 입력합니다.
3. `credentials.h`는 Git에 커밋하지 않습니다.

필요 라이브러리/환경은 원본 프로젝트에서 사용한 ESP8266 Arduino Core, ArduinoJson, PubSubClient 등에 맞춰 구성해야 합니다. 정확한 버전은 현재 소스만으로 확인되지 않습니다.

**주의:** 본인 소유 또는 명시적으로 허가받은 테스트 네트워크에서만 사용하세요. 수집된 단말 식별정보를 공개 저장소에 업로드하지 마세요.
