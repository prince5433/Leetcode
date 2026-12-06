
SELECT
    ROUND(
        -- Numerator: First login ke next day login karne wale players
        COUNT(a.player_id) / (

            -- Denominator: Total unique players count karo
            SELECT COUNT(DISTINCT player_id)
            FROM Activity
        ),
        2 -- Fraction ko 2 decimal places tak round karo
    ) AS fraction

FROM (
    -- Step 1: Har player ki first login date find karo
    SELECT
        player_id,
        MIN(event_date) AS first_login
    FROM Activity
    GROUP BY player_id
) AS first_login

-- Step 2: Original Activity table ke saath JOIN karo
-- Taaki check kar sakein ki player ne next day login kiya ya nahi
JOIN Activity a

    ON a.player_id = first_login.player_id

    -- Step 3: First login date mein exactly 1 day add karke match karo
    AND a.event_date = DATE_ADD(
        first_login.first_login,
        INTERVAL 1 DAY
    );
