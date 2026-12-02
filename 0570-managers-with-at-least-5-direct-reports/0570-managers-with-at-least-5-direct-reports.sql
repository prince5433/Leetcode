SELECT e.name
FROM Employee e
JOIN (
    -- Step 1: Har manager ke under direct reports count karo
    SELECT managerId
    FROM Employee
    GROUP BY managerId

    -- Step 2: Sirf wahi manager IDs rakho jinke 5 ya usse zyada direct reports hain
    HAVING COUNT(*) >= 5
) AS temp

-- Step 3: Manager ki ID ko Employee table ki id se match karo
-- Kyunki manager ka id hi employees ke managerId column mein stored hai
ON e.id = temp.managerId;
