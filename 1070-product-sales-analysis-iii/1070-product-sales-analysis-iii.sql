
SELECT
    s.product_id,
    temp.first_year,
    s.quantity,
    s.price

FROM Sales s

JOIN (
    -- Step 1: Har product ka earliest (first) selling year find karo
    SELECT
        product_id,
        MIN(year) AS first_year
    FROM Sales
    GROUP BY product_id
) AS temp

-- Step 2: Original Sales table ko subquery ke result se match karo
ON s.product_id = temp.product_id

-- Step 3: Sirf first year ki sales entries select karo
AND s.year = temp.first_year;
