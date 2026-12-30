# Write your MySQL query statement below
-- select emp.name from employee as emp where
SELECT 
    emp2.name AS Employee
FROM Employee AS emp1
INNER JOIN Employee AS emp2 
    ON emp1.id = emp2.managerId
WHERE emp2.salary > emp1.salary;
