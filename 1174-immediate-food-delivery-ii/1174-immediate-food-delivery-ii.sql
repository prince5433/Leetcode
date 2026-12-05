
SELECT
    ROUND(
        SUM(
            -- Agar first order immediate hai toh 1,
            -- otherwise 0 return karo
            IF(order_date = customer_pref_delivery_date, 1, 0)
        ) * 100.0 / COUNT(*),

        -- Percentage ko 2 decimal places tak round karo
        2
    ) AS immediate_percentage

FROM Delivery d

JOIN (
    -- Step 1: Har customer ki earliest order date find karo
    SELECT
        customer_id,
        MIN(order_date) AS first_order_date
    FROM Delivery
    GROUP BY customer_id
) AS first_order

-- Step 2: Original table ko first-order result se match karo
-- Customer ID aur first order date dono match hone chahiye
ON d.customer_id = first_order.customer_id
AND d.order_date = first_order.first_order_date;
