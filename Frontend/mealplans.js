```javascript
// Get HTML elements
const mealPlanForm = document.getElementById("mealPlanForm");
const planName = document.getElementById("planName");
const planType = document.getElementById("planType");
const planPrice = document.getElementById("planPrice");
const mealsPerDay = document.getElementById("mealsPerDay");
const planDuration = document.getElementById("planDuration");
const planStatus = document.getElementById("planStatus");
const planDescription = document.getElementById("planDescription");
const editIndex = document.getElementById("editIndex");

const plansTableBody = document.getElementById("plansTableBody");
const searchPlan = document.getElementById("searchPlan");
const emptyMessage = document.getElementById("emptyMessage");

// Load meal plans from localStorage
let mealPlans = [];

try {
    const savedPlans = JSON.parse(localStorage.getItem("cloudBiteMealPlans"));
    mealPlans = Array.isArray(savedPlans) ? savedPlans : [];
} catch (error) {
    mealPlans = [];
}

// Save meal plans
function saveMealPlans() {
    localStorage.setItem("cloudBiteMealPlans", JSON.stringify(mealPlans));
}

// Display meal plans
function displayMealPlans(list = mealPlans) {
    plansTableBody.innerHTML = "";

    list.forEach((plan) => {
        const row = document.createElement("tr");

        const values = [
            plan.name,
            plan.type,
            "Rs. " + plan.price,
            plan.meals,
            plan.duration + " Days"
        ];

        values.forEach((value) => {
            const cell = document.createElement("td");
            cell.textContent = value;
            row.appendChild(cell);
        });

        const statusCell = document.createElement("td");
        const statusBadge = document.createElement("span");

        statusBadge.textContent = plan.status;
        statusBadge.className =
            plan.status === "Active"
                ? "status active"
                : "status inactive";

        statusCell.appendChild(statusBadge);
        row.appendChild(statusCell);

        const actionCell = document.createElement("td");

        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "action-btn";
        editButton.addEventListener("click", () => {
            editMealPlan(mealPlans.indexOf(plan));
        });

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "action-btn delete-btn";
        deleteButton.addEventListener("click", () => {
            deleteMealPlan(mealPlans.indexOf(plan));
        });

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);
        row.appendChild(actionCell);

        plansTableBody.appendChild(row);
    });

    emptyMessage.style.display = list.length === 0 ? "block" : "none";

    updateStats();
}

// Update statistics
function updateStats() {
    document.getElementById("totalPlans").textContent =
        mealPlans.length;

    document.getElementById("activePlans").textContent =
        mealPlans.filter(plan => plan.status === "Active").length;

    document.getElementById("inactivePlans").textContent =
        mealPlans.filter(plan => plan.status === "Inactive").length;
}

// Clear form
function clearForm() {
    mealPlanForm.reset();
    editIndex.value = "";
    document.getElementById("submitBtn").textContent = "Add Meal Plan";
}

// Add or Update Meal Plan
mealPlanForm.addEventListener("submit", function(event) {
    event.preventDefault();

    const name = planName.value.trim();
    const type = planType.value;
    const price = Number(planPrice.value);
    const meals = Number(mealsPerDay.value);
    const duration = Number(planDuration.value);
    const status = planStatus.value;
    const description = planDescription.value.trim();

    if (!name || !type || !description) {
        alert("Please fill all fields.");
        return;
    }

    if (price <= 0 || meals <= 0 || duration <= 0) {
        alert("Price, meals and duration must be greater than zero.");
        return;
    }

    const duplicateName = mealPlans.some((plan, index) =>
        plan.name.toLowerCase() === name.toLowerCase() &&
        index !== Number(editIndex.value)
    );

    if (duplicateName) {
        alert("This meal plan already exists!");
        return;
    }

    const plan = {
        name,
        type,
        price,
        meals,
        duration,
        status,
        description
    };

    if (editIndex.value === "") {
        mealPlans.push(plan);
        alert("Meal plan added successfully!");
    } else {
        mealPlans[Number(editIndex.value)] = plan;
        alert("Meal plan updated successfully!");
    }

    saveMealPlans();
    displayMealPlans();
    clearForm();
});

// Edit Meal Plan
function editMealPlan(index) {
    const plan = mealPlans[index];

    planName.value = plan.name;
    planType.value = plan.type;
    planPrice.value = plan.price;
    mealsPerDay.value = plan.meals;
    planDuration.value = plan.duration;
    planStatus.value = plan.status;
    planDescription.value = plan.description;

    editIndex.value = index;
    document.getElementById("submitBtn").textContent = "Update Meal Plan";

    window.scrollTo({ top: 0, behavior: "smooth" });
}

// Delete Meal Plan
function deleteMealPlan(index) {
    if (confirm("Are you sure you want to delete this meal plan?")) {
        mealPlans.splice(index, 1);

        saveMealPlans();
        displayMealPlans();
        clearForm();

        alert("Meal plan deleted successfully!");
    }
}

// Search Meal Plan
searchPlan.addEventListener("input", function() {
    const searchText = this.value.toLowerCase();

    const filteredPlans = mealPlans.filter(plan =>
        plan.name.toLowerCase().includes(searchText) ||
        plan.type.toLowerCase().includes(searchText)
    );

    displayMealPlans(filteredPlans);
});

// Clear button
document.getElementById("clearBtn").addEventListener("click", clearForm);

// Initial display
displayMealPlans();
```