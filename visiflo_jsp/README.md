# JSP 중간 검증 코드

이 폴더의 JSP/Java 코드는 최종 Node-RED 대시보드가 아닙니다. MySQL에 저장된 집계 데이터를 JSP 화면에서 조회할 수 있는지 확인하기 위해 만든 중간 단계의 테스트 코드입니다.

<!-- `visifloDao.java`의 직접 JDBC 연결 경로는 다음 환경변수를 사용합니다.

- `VISIFLO_DB_URL`
- `VISIFLO_DB_USER`
- `VISIFLO_DB_PASSWORD`

기존 코드에는 JNDI 커넥션 풀을 사용하는 `connection_Pool()` 경로도 남아 있습니다. 해당 경로를 실행하려면 Tomcat 등의 서버에 `jdbc/pool` 리소스를 별도로 설정해야 합니다. -->
