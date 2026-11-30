SELECT
    score, -- Original score display karo
    DENSE_RANK() OVER(ORDER BY score DESC) AS `rank`
    -- Highest score ko rank 1 do
    -- Same scores ko same rank milegi
    -- DENSE_RANK next rank skip nahi karta
FROM Scores
ORDER BY score DESC; -- Final output ko highest score se lowest score tak sort karo