
SELECT customer_id
FROM Customer
GROUP BY customer_id
HAVING COUNT(DISTINCT product_key) = (
    -- Product table mein total unique products count karo
    SELECT COUNT(*)
    FROM Product
);
-- GROUP BY: Har customer ka separate group banega
-- COUNT(DISTINCT product_key): Customer ne kitne unique products buy kiye
-- HAVING: Sirf wahi customers select honge jinka purchased product count
-- Product table ke total products ke count ke equal hai
