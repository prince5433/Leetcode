
SELECT
    user_id, -- Har user ki ID

    ROUND(
        AVG(IF(activity_type = 'free_trial', activity_duration, NULL)),
        2
    ) AS trial_avg_duration, -- Sirf free_trial days ka average

    ROUND(
        AVG(IF(activity_type = 'paid', activity_duration, NULL)),
        2
    ) AS paid_avg_duration -- Sirf paid days ka average

FROM UserActivity

GROUP BY user_id -- Har user ki saari activities ko ek group mein combine karo

HAVING
    COUNT(IF(activity_type = 'free_trial', 1, NULL)) > 0
    -- Check karo ki user ne free trial kiya hai

    AND COUNT(IF(activity_type = 'paid', 1, NULL)) > 0
    -- Check karo ki user ne paid subscription bhi liya hai

ORDER BY user_id; -- User IDs ascending order mein
