 # Write your MySQL query statement below

SELECT
    d.name AS Department,
    e.name AS Employee,
    e.salary AS Salary

FROM (
    SELECT
        id,
        name,
        salary,
        departmentId,

        -- DENSE_RANK har employee ko salary ke basis par rank dega
        -- PARTITION BY departmentId:
        -- Har department ki ranking independently start hogi
        -- ORDER BY salary DESC:
        -- Highest salary ko rank 1 milegi
        -- Same salary wale employees ko same rank milegi
        -- DENSE_RANK mein rank skip nahi hoti
        DENSE_RANK() OVER (
            PARTITION BY departmentId
            ORDER BY salary DESC
        ) AS rnk

    FROM Employee

) AS e

-- Employee table mein sirf departmentId hai
-- Department table se JOIN karke department ka actual name nikalenge
JOIN Department d
    ON e.departmentId = d.id

-- Sirf top 3 unique salary ranks wale employees chahiye
-- Rank 1, 2 aur 3 include honge
-- Same rank wale saare employees output mein aayenge
WHERE e.rnk <= 3;