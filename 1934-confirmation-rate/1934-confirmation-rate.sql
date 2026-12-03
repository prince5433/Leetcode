
SELECT
    s.user_id,

    ROUND(
        IFNULL(
            -- Confirmed requests count / Total requests count
            SUM(IF(c.action = 'confirmed', 1, 0)) / COUNT(c.action),

            -- Agar user ne koi request nahi ki, toh rate 0 rakho
            0
        ),
        2
    ) AS confirmation_rate

FROM Signups s

-- LEFT JOIN taaki bina confirmation request wale users bhi output mein aayein
LEFT JOIN Confirmations c
    ON s.user_id = c.user_id

-- Har user ka alag group banega
GROUP BY s.user_id;
