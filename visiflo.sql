INSERT INTO WIFIDATA1
(
    date_scan,
    node,
    every10,
    maccount
)

SELECT
    date_scan,

    Node,

    CONCAT(
        SUBSTRING(Seq,1,2),
        ':',
        LPAD(
            FLOOR(
                CAST(SUBSTRING(Seq,4,2) AS UNSIGNED)/10
            )*10,
            2,
            '0'
        )
    ) AS every10,

    COUNT(DISTINCT MAC) AS maccount

FROM ESP

GROUP BY
    date_scan,
    Node,
    SUBSTRING(Seq,1,2),
    FLOOR(
        CAST(SUBSTRING(Seq,4,2) AS UNSIGNED)/10
    );