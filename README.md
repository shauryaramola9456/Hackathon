# Hackathon
# EcoCampus – Smart Campus Sustainability Analyzer

## 1. Project Title
**EcoCampus – Smart Campus Sustainability Analyzer**

**Team Name:** Eco Vision  
**Group:** B-30

## 2. Introduction
EcoCampus is a simple C program made to check the basic sustainability of a college campus.

A campus uses electricity and water, produces waste, and also needs greenery. Normally, all this information is available separately, which makes it difficult to understand the overall sustainability of the campus.

EcoCampus brings this information together and converts it into simple scores.

## 3. Problem Statement
It is difficult to understand the overall sustainability of a campus by looking at electricity, water, waste, and greenery data separately.

Our project solves this problem by calculating sustainability scores and giving one overall **Eco Score**.

## 4. Objective
The main objectives of EcoCampus are:

- To check the basic sustainability of a campus.
- To calculate Energy, Water, Waste, and Green scores.
- To calculate one Overall Eco Score.
- To give an Eco Grade.
- To identify weak areas.
- To provide simple suggestions for improvement.

## 5. Inputs Required
The program takes the following information from the user:

- Campus name
- Number of students and staff
- Grid electricity used
- Solar electricity used
- Total water used
- Rainwater used
- Total waste generated
- Recycled waste
- Number of trees

## 6. How the Program Works
First, the user enters the campus information.

The program checks whether the entered values are valid.

After that, it calculates four sustainability scores:

**Energy Score:**  
Solar / (Grid + Solar) × 100

**Water Score:**  
Rainwater / Total Water × 100

**Waste Score:**  
Recycled Waste / Total Waste × 100

**Green Score:**  
Trees / People × 1000

The Green Score is limited to a maximum value of 100.

The program then calculates:

**Overall Eco Score = (Energy Score + Water Score + Waste Score + Green Score) / 4**

## 7. Eco Grade
According to the Overall Eco Score, the program gives a grade:

- **80 or above → Grade A**
- **60 to below 80 → Grade B**
- **40 to below 60 → Grade C**
- **Below 40 → Grade D**

## 8. Suggestions
If any sustainability score is below 50, the program gives a suggestion.

For example:

- Low Energy Score → Increase the use of solar energy.
- Low Water Score → Increase rainwater harvesting.
- Low Waste Score → Increase waste recycling.
- Low Green Score → Plant more trees.

If all four scores are 50 or above, the program tells the user that the campus is performing well.

## 9. C Concepts Used
The project uses basic C programming concepts such as:

- Variables and data types
- `printf()` and `scanf()`
- Strings
- Arrays
- Array of strings
- `while` loop
- `for` loop
- `if`, `else-if`, and `else`
- Arithmetic operators
- Logical and relational operators
- Type casting
- Comments

## 10. Input Validation
The program checks incorrect inputs before doing calculations.

For example:

- Number of people must be greater than zero.
- Electricity values cannot be negative.
- Grid and solar electricity cannot both be zero.
- Total water must be greater than zero.
- Rainwater cannot be greater than total water.
- Total waste must be greater than zero.
- Recycled waste cannot be greater than total waste.
- Number of trees cannot be negative.

If an invalid value is entered, the program asks the user to enter it again.

## 11. Algorithm
1. Start the program.
2. Enter the campus name.
3. Enter the number of people.
4. Enter electricity, water, waste, and tree data.
5. Check whether all inputs are valid.
6. Calculate Energy Score.
7. Calculate Water Score.
8. Calculate Waste Score.
9. Calculate Green Score.
10. Store the four scores in an array.
11. Calculate the Overall Eco Score using a loop.
12. Give an Eco Grade according to the Overall Eco Score.
13. Check which scores are below 50.
14. Display suitable improvement suggestions.
15. Display the final result.
16. End the program.

## 12. Expected Output
The program displays:

- Campus name
- Energy Score
- Water Score
- Waste Score
- Green Score
- Overall Eco Score
- Eco Grade
- Suggestions for improvement

## 13. Conclusion
EcoCampus is a simple first-level sustainability checking tool.

It combines different campus data into one easy result and helps identify areas that need improvement.

The project shows how basic C programming concepts can be used to solve a practical sustainability-related problem.
