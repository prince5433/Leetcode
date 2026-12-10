(
    SELECT
        Users.name AS results
    FROM Users

    -- Users aur MovieRating ko connect kar rahe hain
    -- Taaki pata chale kis user ne kaunsi movie rate ki hai
    JOIN MovieRating
        ON Users.user_id = MovieRating.user_id

    -- Har user ka alag group banayenge
    GROUP BY Users.user_id, Users.name

    -- COUNT(*) batayega ki har user ne kitni movies rate ki hain
    -- DESC: Sabse zyada ratings wala user sabse upar
    -- Users.name ASC: Tie hone par alphabetical order mein smaller name
    ORDER BY COUNT(*) DESC, Users.name ASC

    -- Sirf top user chahiye
    LIMIT 1
)

UNION ALL

(
    SELECT
        Movies.title AS results
    FROM Movies

    -- Movies aur MovieRating ko connect kar rahe hain
    -- Taaki har movie ki ratings aur uska title mil sake
    JOIN MovieRating
        ON Movies.movie_id = MovieRating.movie_id

    -- Sirf February 2020 ki ratings consider karenge
    -- 1 February included hai aur 1 March excluded hai
    WHERE
        MovieRating.created_at >= '2020-02-01'
        AND MovieRating.created_at < '2020-03-01'

    -- Har movie ka alag group banayenge
    GROUP BY Movies.movie_id, Movies.title

    -- AVG(rating): Har movie ki average rating calculate karega
    -- DESC: Highest average rating wali movie pehle
    -- Movies.title ASC: Average tie hone par alphabetical order
    ORDER BY AVG(MovieRating.rating) DESC, Movies.title ASC

    -- Sirf highest average rating wali movie chahiye
    LIMIT 1
);