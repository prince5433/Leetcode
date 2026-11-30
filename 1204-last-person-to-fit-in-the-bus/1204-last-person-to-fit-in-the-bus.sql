SELECT
    person_name -- Last person ka naam return karna hai
FROM (
    SELECT
        person_name,
        turn,
        SUM(weight) OVER (ORDER BY turn) AS total_weight
        -- Turn ke order mein cumulative weight calculate karo
        -- Har row mein current person tak ka total weight milega
    FROM Queue
) AS temp -- Inner query ke result ko temporary table ka naam diya

WHERE total_weight <= 1000
-- Sirf un people ko select karo jinke aane ke baad
-- bus ka total weight 1000 kg se exceed nahi hota

ORDER BY turn DESC
-- Eligible people mein sabse last turn wale ko pehle lao

LIMIT 1;
-- Sirf last eligible person ka naam return karo