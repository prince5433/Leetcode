
SELECT
    -- Har product ki ID
    p.product_id,

    -- Agar 16 August tak price change nahi hui,
    -- toh initial price 10 return karo
    IFNULL(latest.new_price, 10) AS price

FROM (
    -- Saare unique products nikalo,
    -- taaki unchanged products bhi output mein aayein
    SELECT DISTINCT product_id
    FROM Products
) AS p

LEFT JOIN (
    -- Har product ki latest change date par uski price nikalo
    SELECT
        p1.product_id,
        p1.new_price
    FROM Products p1

    JOIN (
        -- 16 August 2019 tak har product ki maximum change date find karo
        SELECT
            product_id,
            MAX(change_date) AS latest_date
        FROM Products
        WHERE change_date <= '2019-08-16'
        GROUP BY product_id
    ) AS temp

    -- Product ID aur latest change date dono match karo
    ON p1.product_id = temp.product_id
    AND p1.change_date = temp.latest_date

) AS latest

-- Saare products ko unki latest available price se match karo
ON p.product_id = latest.product_id;
