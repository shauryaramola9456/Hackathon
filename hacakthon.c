#include <stdio.h>
#include <string.h>

/* EcoCampus: beginner-friendly C hackathon project.
   Scores and emission factors are illustrative, not official audits. */
typedef struct {
    char name[60];
    int people, trees;
    double grid, solar, water, rain, waste, recycled;
} Campus;

const char *labels[4] = {"Energy", "Water", "Waste", "Green"};
const double weights[4] = {0.30, 0.25, 0.25, 0.20};
Campus campus;
int ready = 0;

double clamp(double x) { return x < 0 ? 0 : (x > 100 ? 100 : x); }
/* Recursion: add weighted scores, one category at a time. */
double weightedSum(double scores[], int n) {
    if (n == 0) return 0;
    return scores[n-1] * weights[n-1] + weightedSum(scores, n-1);
}
void flushLine(void) { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
double number(const char *prompt, double min, double max) {
    double x; int ok;
    do {
        printf("%s", prompt);
        ok = scanf("%lf", &x);
        flushLine();
        if (ok == 1 && x >= min && x <= max) return x;
        puts("Invalid value. Please try again.");
    } while (1);
}
void enter(Campus *c) {
    printf("\nCampus name: ");
    if (!fgets(c->name, sizeof(c->name), stdin)) return;
    c->name[strcspn(c->name, "\n")] = 0;
    c->people = (int)number("Students + staff: ", 1, 10000000);
    c->grid = number("Grid electricity (kWh/month): ", 0, 1e9);
    c->solar = number("Solar electricity (kWh/month): ", 0, 1e9);
    c->water = number("Water used (litres/month): ", 0, 1e10);
    c->rain = number("Rainwater used (litres/month): ", 0, c->water);
    c->waste = number("Waste generated (kg/month): ", 0, 1e9);
    c->recycled = number("Waste recycled (kg/month): ", 0, c->waste);
    c->trees = (int)number("Number of trees: ", 0, 10000000);
    ready = 1;
    puts("\nCampus data recorded successfully!");
}
/* Energy: 50% renewable share + 50% consumption efficiency.
   Targets: 100% renewable; <=20 kWh/person/month is efficient.
   Water: 50% rainwater share + 50% consumption efficiency.
   Target: <=1000 litres/person/month.
   Waste: recycling rate. Green: 30 trees per 100 people. */
double score(Campus c, double s[]) {
    double total = c.grid + c.solar;
    double energyPerPerson = total / c.people;
    double waterPerPerson = c.water / c.people;
    double renewable = total > 0 ? 100 * c.solar / total : 0;
    double rainShare = c.water > 0 ? 100 * c.rain / c.water : 0;
    double recycling = c.waste > 0 ? 100 * c.recycled / c.waste : 0;
    s[0] = clamp(0.5 * renewable + 0.5 * clamp(100 * 20 / (energyPerPerson > 0 ? energyPerPerson : 20)));
    s[1] = clamp(0.5 * rainShare + 0.5 * clamp(100 * 1000 / (waterPerPerson > 0 ? waterPerPerson : 1000)));
    s[2] = clamp(recycling);
    s[3] = clamp(100.0 * c.trees / (0.30 * c.people));
    return weightedSum(s, 4);
}
/* Operational estimate only: grid + unrecycled waste. */
double carbon(Campus c) { return c.grid * 0.70 + (c.waste - c.recycled) * 0.45; }
char grade(double s) { return s >= 90 ? 'A' : s >= 75 ? 'B' : s >= 60 ? 'C' : s >= 40 ? 'D' : 'F'; }
void bars(double value) {
    int i;
    putchar('[');
    for (i = 0; i < 20; i++) putchar(i < (int)(value / 5) ? '#' : '.');
    putchar(']');
}
void dashboard(Campus c) {
    double s[4], total = score(c, s);
    int i;
    printf("\n============= ECOCAMPUS DASHBOARD =============\n");
    printf("Campus: %s\n", c.name);
    for (i = 0; i < 4; i++) {
        printf("%-8s ", labels[i]); bars(s[i]); printf(" %5.1f/100\n", s[i]);
    }
    printf("------------------------------------------------\n");
    printf("ECO SCORE: %.1f/100 | GRADE: %c\n", total, grade(total));
    printf("Estimated emissions: %.1f kg CO2/month\n", carbon(c));
}
void advice(Campus c) {
    double s[4]; int i, issues = 0;
    score(c, s);
    const char *tips[4] = {
        "Install solar panels and switch off unused equipment.",
        "Harvest rainwater and repair water leaks.",
        "Separate waste and increase recycling.",
        "Plant and maintain more native trees."
    };
    puts("\n============= SMART ECO ALERTS =============");
    for (i = 0; i < 4; i++) {
        if (s[i] < 40) { printf("[HIGH] %s: %s\n", labels[i], tips[i]); issues++; }
        else if (s[i] < 70) { printf("[MEDIUM] %s: %s\n", labels[i], tips[i]); issues++; }
        else printf("[GOOD] %s is performing well.\n", labels[i]);
    }
    if (issues == 0) puts("No major issues found. Keep monitoring!");
}
void simulator(Campus c) {
    Campus future = c;
    double before[4], after[4], oldScore = score(c, before), newScore;
    double solarAdded, recycledAdded, reduction;
    int newTrees, i;
    puts("\n============= FUTURE SIMULATOR =============");
    solarAdded = number("Extra solar (kWh/month): ", 0, 1e9);
    recycledAdded = number("Extra recycled waste (kg/month): ", 0, c.waste - c.recycled);
    newTrees = (int)number("Additional trees: ", 0, 10000000 - c.trees);
    reduction = number("Reduce grid electricity by (%): ", 0, 100);
    future.solar += solarAdded;
    future.recycled += recycledAdded;
    future.trees += newTrees;
    future.grid *= (1 - reduction / 100);
    newScore = score(future, after);
    puts("\nCATEGORY        BEFORE       AFTER");
    for (i = 0; i < 4; i++) printf("%-14s  %6.1f       %6.1f\n", labels[i], before[i], after[i]);
    printf("-----------------------------------------\n");
    printf("Eco Score:      %6.1f  ->   %6.1f\n", oldScore, newScore);
    printf("Grade:          %6c  ->   %6c\n", grade(oldScore), grade(newScore));
    printf("Score change:   %+.1f points\n", newScore - oldScore);
    printf("Carbon before:  %.1f kg CO2/month\n", carbon(c));
    printf("Carbon after:   %.1f kg CO2/month\n", carbon(future));
    printf("CO2 saved:      %.1f kg/month\n", carbon(c) - carbon(future));
    puts("Simulation only: original campus data remains unchanged.");
}
/* Budget planner: compare all 16 combinations of four sample projects.
   Costs and benefits are illustrative, not supplier quotations. */
void applyProject(Campus *c, int id) {
    if (id == 0) { /* Solar: displaces existing grid use */
        double shift = c->grid < 500 ? c->grid : 500;
        c->grid -= shift; c->solar += shift;
    } else if (id == 1) { /* Rainwater replaces part of supplied water */
        double available = c->water - c->rain;
        c->rain += available < 10000 ? available : 10000;
    } else if (id == 2) { /* Recycling existing waste */
        double available = c->waste - c->recycled;
        c->recycled += available < 150 ? available : 150;
    } else if (id == 3) {
        c->trees += 50;
    }
}
void budgetPlanner(Campus c) {
    const char *names[4] = {"Solar upgrade", "Rainwater setup", "Recycling bins", "Plant 50 trees"};
    const int costs[4] = {30000, 12000, 5000, 8000};
    double budget = number("Enter sustainability budget (Rs): ", 0, 100000000);
    double scores[4], base = score(c, scores), bestGain = -1;
    double baseCO2 = carbon(c), bestCO2 = baseCO2;
    int mask, bestMask = 0, bestCost = 0, i;
    puts("\n--- SAMPLE PROJECT OPTIONS (illustrative costs) ---");
    for (i = 0; i < 4; i++) printf("%d. %-20s Rs %d\n", i + 1, names[i], costs[i]);
    for (mask = 0; mask < 16; mask++) {
        Campus trial = c;
        int cost = 0;
        double gain, co2;
        for (i = 0; i < 4; i++)
            if (mask & (1 << i)) cost += costs[i];
        if (cost > budget) continue;
        for (i = 0; i < 4; i++)
            if (mask & (1 << i)) applyProject(&trial, i);
        gain = score(trial, scores) - base;
        co2 = carbon(trial);
        if (gain > bestGain + 0.00001 ||
            (gain >= bestGain - 0.00001 && co2 < bestCO2 - 0.00001)) {
            bestGain = gain; bestMask = mask; bestCost = cost; bestCO2 = co2;
        }
    }
    puts("\n============= RECOMMENDED BUDGET PLAN =============");
    if (!bestMask) puts("No project improves this score within the budget.");
    else for (i = 0; i < 4; i++)
        if (bestMask & (1 << i)) printf("- %s (Rs %d)\n", names[i], costs[i]);
    printf("Budget: Rs %.0f | Planned spend: Rs %d | Remaining: Rs %.0f\n",
           budget, bestCost, budget - bestCost);
    printf("Eco score: %.1f -> %.1f (%+.1f points)\n", base, base + bestGain, bestGain);
    printf("Estimated CO2: %.1f -> %.1f kg/month (saved %.1f kg/month)\n",
           baseCO2, bestCO2, baseCO2 - bestCO2);
    puts("Planner maximizes Eco Score using fixed sample project assumptions.");
    puts("Actual costs, feasibility and savings must be verified.");
}

void report(Campus c) {
    FILE *f = fopen("EcoCampus_Report.txt", "w");
    double s[4], total = score(c, s);
    int i;
    if (!f) { puts("Could not create report."); return; }
    fprintf(f, "ECOCAMPUS SUSTAINABILITY REPORT\nCampus: %s\nPeople: %d\n\n", c.name, c.people);
    for (i = 0; i < 4; i++) fprintf(f, "%s: %.1f/100\n", labels[i], s[i]);
    fprintf(f, "\nOverall: %.1f/100 | Grade: %c\n", total, grade(total));
    fprintf(f, "Estimated CO2: %.1f kg/month\n", carbon(c));
    fprintf(f, "\nRecommended improvements:\n");
    for (i = 0; i < 4; i++)
        if (s[i] < 70) fprintf(f, "- Improve %s performance.\n", labels[i]);
    fprintf(f, "\nNote: Illustrative scoring thresholds and emission factors.\n");
    fclose(f);
    puts("Report saved as EcoCampus_Report.txt");
}
int main(void) {
    int choice;
    do {
        puts("\n========== ECOCAMPUS ==========\n1. Enter campus data\n2. Eco dashboard\n3. Smart alerts and recommendations\n4. Future sustainability simulator\n5. Generate text report\n6. Budget-based sustainability planner\n0. Exit");
        choice = (int)number("Choose: ", 0, 6);
        if (choice == 1) enter(&campus);
        else if (choice && !ready) puts("Please enter campus data first.");
        else if (choice == 2) dashboard(campus);
        else if (choice == 3) advice(campus);
        else if (choice == 4) simulator(campus);
        else if (choice == 5) report(campus);
        else if (choice == 6) budgetPlanner(campus);
    } while (choice != 0);
    puts("Thank you for using EcoCampus!");
    return 0;
}