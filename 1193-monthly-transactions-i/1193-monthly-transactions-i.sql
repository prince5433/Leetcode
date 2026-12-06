
SELECT
    DATE_FORMAT(trans_date, '%Y-%m') AS month,
    country,

    COUNT(*) AS trans_count,

    -- Sirf approved transactions count karo
    SUM(IF(state = 'approved', 1, 0)) AS approved_count,

    -- Sabhi transactions ka total amount
    SUM(amount) AS trans_total_amount,

    -- Sirf approved transactions ka total amount
    SUM(IF(state = 'approved', amount, 0)) AS approved_total_amount

FROM Transactions

-- Har month aur country ka separate group banao
GROUP BY DATE_FORMAT(trans_date, '%Y-%m'), country;
