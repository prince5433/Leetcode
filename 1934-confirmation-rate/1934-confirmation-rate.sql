
SELECT
    s.user_id,

    ROUND(
        IF(
            -- Agar user ne koi confirmation request nahi ki,
            -- toh division by zero avoid karne ke liye rate 0 return karo
            COUNT(c.action) = 0,

            0,

            -- Confirmed requests ka count / Total requests ka count
            SUM(IF(c.action = 'confirmed', 1, 0)) / COUNT(c.action)
        ),

        -- Confirmation rate ko 2 decimal places tak round karo
        2
    ) AS confirmation_rate

FROM Signups s

-- LEFT JOIN se saare signup users include honge,
-- chahe unhone koi confirmation request ki ho ya nahi
LEFT JOIN Confirmations c
    ON s.user_id = c.user_id

-- Har user ke liye alag group banega
GROUP BY s.user_id;
