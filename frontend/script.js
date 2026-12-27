
// Load saved expenses and budget

let expenses = JSON.parse(
    localStorage.getItem("expenses") || "[]"
);

let budget = Number(
    localStorage.getItem("budget") || 0
);

let chart = null;


// Save data in browser storage

function saveData() {
    localStorage.setItem(
        "expenses",
        JSON.stringify(expenses)
    );

    localStorage.setItem(
        "budget",
        budget
    );
}


// Show expense form

function showForm() {
    document.getElementById("amount").focus();

    document.getElementById("addExpense").scrollIntoView({
        behavior: "smooth"
    });
}


// Set monthly budget

function setBudget() {
    const value = Number(
        prompt("Enter your monthly budget:")
    );

    if (Number.isFinite(value) && value > 0) {
        budget = value;

        saveData();
        updateDashboard();

        alert("Budget saved successfully!");
    }
}


// Add new expense

const form = document.getElementById("expenseForm");

form.addEventListener("submit", function(event) {

    event.preventDefault();

    const amount = Number(
        document.getElementById("amount").value
    );

    const category =
        document.getElementById("category").value;

    const description =
        document.getElementById("description").value.trim();

    const date =
        document.getElementById("date").value;

    if (
        !Number.isFinite(amount) ||
        amount <= 0 ||
        !description ||
        !date
    ) {
        alert("Please enter valid expense details.");
        return;
    }

    expenses.push({

        id: Date.now(),

        amount: amount,

        category: category,

        description: description,

        date: date

    });

    saveData();

    form.reset();

    updateDashboard();

    alert("Expense added successfully!");

});


// Delete expense

function deleteExpense(id) {

    expenses = expenses.filter(
        expense => expense.id !== id
    );

    saveData();

    updateDashboard();

}


// Update dashboard

function updateDashboard() {

    const now = new Date();

    const month = now.getMonth();

    const year = now.getFullYear();


    // Get current month's expenses

    const monthlyExpenses = expenses.filter(e => {

        const d = new Date(e.date + "T00:00:00");

        return (
            d.getMonth() === month &&
            d.getFullYear() === year
        );

    });


    // Calculate total spending

    const total = monthlyExpenses.reduce(
        (sum, e) => sum + e.amount,
        0
    );


    // Update summary cards

    document.getElementById("total").textContent =
        "₹" + total.toFixed(2);

    document.getElementById("budget").textContent =
        "₹" + budget.toFixed(2);

    document.getElementById("remaining").textContent =
        "₹" + (budget - total).toFixed(2);


    // Update budget progress

    const percentage = budget > 0
        ? Math.min((total / budget) * 100, 100)
        : 0;

    document.getElementById("progressBar").style.width =
        percentage + "%";

    document.getElementById("progressText").textContent =
        budget > 0
        ? percentage.toFixed(1) + "% of monthly budget used"
        : "No budget set";


    // Display transactions

    const list = document.getElementById("expenseList");

    list.innerHTML = "";

    [...expenses].reverse().forEach(e => {

        const row = document.createElement("tr");

        const values = [
            e.category,
            e.description,
            e.date,
            "₹" + e.amount.toFixed(2)
        ];

        values.forEach(value => {

            const cell = document.createElement("td");

            cell.textContent = value;

            row.appendChild(cell);

        });


        // Delete button

        const action = document.createElement("td");

        const btn = document.createElement("button");

        btn.textContent = "Delete";

        btn.className = "delete-btn";

        btn.addEventListener("click", () => {
            deleteExpense(e.id);
        });

        action.appendChild(btn);

        row.appendChild(action);

        list.appendChild(row);

    });


    // Update category chart

    updateChart(monthlyExpenses);

}


// Create expense chart

function updateChart(data) {

    const categories = {};

    data.forEach(e => {

        categories[e.category] =
            (categories[e.category] || 0) + e.amount;

    });


    const canvas = document.getElementById("expenseChart");

    if (!window.Chart) {
        canvas.parentElement.querySelector("h3").textContent =
            "Expense Categories (Chart library unavailable)";
        return;
    }

    if (chart) {
        chart.destroy();
    }


    chart = new Chart(canvas, {

        type: "doughnut",

        data: {

            labels: Object.keys(categories),

            datasets: [{

                data: Object.values(categories),

                backgroundColor: [
                    "#5068bd",
                    "#50a88b",
                    "#f0b45b",
                    "#d87575",
                    "#9a80c5",
                    "#65a8bd"
                ],

                borderWidth: 2,

                borderColor: "#ffffff"

            }]

        },

        options: {

            responsive: true,

            plugins: {

                legend: {

                    position: "bottom"

                }

            }

        }

    });

}


// Set today's date automatically

document.getElementById("date").value =
    new Date().toISOString().split("T")[0];


// Load dashboard when website opens

updateDashboard();
