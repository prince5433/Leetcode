SELECT
    id, -- Person ki unique ID
    COUNT(*) AS num -- Us person ki total friend entries count karo
FROM (
    SELECT requester_id AS id
    FROM RequestAccepted -- Request bhejne wale person ki ID lo

    UNION ALL

    SELECT accepter_id AS id
    FROM RequestAccepted -- Request accept karne wale person ki ID bhi lo
) AS friends -- Dono columns ki IDs ko ek hi column mein combine karo

GROUP BY id -- Har person ki saari entries ko ek group mein rakho
ORDER BY num DESC -- Sabse zyada friends wale person ko pehle rakho
LIMIT 1; -- Maximum friends wale person ko return karo