# Write your MySQL query statement below
SELECT
ROUND(
    SUM(
       
     IF(order_date=customer_pref_delivery_date,1,0))*100.0/COUNT(*),2)
        AS immediate_percentage
FROM Delivery d
JOIN
(SELECT
customer_id,
min(order_date) AS first_order_date
FROM Delivery
GROUP BY customer_id) AS first_order
ON d.customer_id=first_order.customer_id
AND  d.order_date=first_order.first_order_date;