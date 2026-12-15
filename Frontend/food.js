
// =====================================
// CLOUD BITE FOOD MANAGEMENT
// =====================================

// Food records array
let foods = [];

// Get HTML elements
const foodForm = document.getElementById("foodForm");
const foodName = document.getElementById("foodName");
const foodCategory = document.getElementById("foodCategory");
const foodPrice = document.getElementById("foodPrice");
const foodAvailability = document.getElementById("foodAvailability");
const foodDescription = document.getElementById("foodDescription");
const foodTableBody = document.getElementById("foodTableBody");
const searchFood = document.getElementById("searchFood");
const emptyMessage = document.getElementById("emptyMessage");
const editIndex = document.getElementById("editIndex");
const submitBtn = document.getElementById("submitBtn");
const formTitle = document.getElementById("formTitle");

// Save food records in browser storage
function saveFoods() {
    localStorage.setItem("cloudBiteFoods", JSON.stringify(foods));
}

// Load saved food records
function loadFoods() {
    const savedFoods = localStorage.getItem("cloudBiteFoods");

    if (savedFoods) {
        try {
            const parsedFoods = JSON.parse(savedFoods);

            if (Array.isArray(parsedFoods)) {
                foods = parsedFoods;
            }
        } catch (error) {
            console.error("Could not load saved foods:", error);
            foods = [];
        }
    }

    displayFoods();
}

// Add or Update Food
foodForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const name = foodName.value.trim();
    const category = foodCategory.value;
    const price = Number(foodPrice.value);
    const availability = foodAvailability.value;
    const description = foodDescription.value.trim();

    if (!name || !category || !description || !Number.isFinite(price) || price <= 0) {
        alert("Please enter valid food details.");
        return;
    }

    const food = {
        name: name,
        category: category,
        price: price,
        availability: availability,
        description: description
    };

    // Update existing food
    if (editIndex.value !== "") {

        const index = Number(editIndex.value);

        if (!Number.isInteger(index) || !foods[index]) {
            alert("Food record not found.");
            resetForm();
            return;
        }

        foods[index] = food;

        alert("Food updated successfully!");

    }

    // Add new food
    else {

        foods.push(food);

        alert("Food added successfully!");

    }

    saveFoods();
    displayFoods();
    resetForm();

});


// Display Food Records
function displayFoods(list = foods) {

    foodTableBody.innerHTML = "";

    if (list.length === 0) {

        emptyMessage.style.display = "block";
        emptyMessage.textContent = foods.length === 0
            ? "No food items added yet."
            : "No matching food items found.";

        return;

    }

    emptyMessage.style.display = "none";

    list.forEach(function(food) {

        const originalIndex = foods.indexOf(food);

        const row = document.createElement("tr");

        const nameCell = document.createElement("td");
        nameCell.textContent = food.name;

        const categoryCell = document.createElement("td");
        categoryCell.textContent = food.category;

        const priceCell = document.createElement("td");
        priceCell.textContent = "Rs. " + food.price;

        const availabilityCell = document.createElement("td");
        const status = document.createElement("span");

        status.textContent = food.availability;
        status.className = food.availability === "Available"
            ? "available"
            : "unavailable";

        availabilityCell.appendChild(status);

        const descriptionCell = document.createElement("td");
        descriptionCell.textContent = food.description;

        const actionCell = document.createElement("td");

        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "edit-btn";
        editButton.addEventListener("click", function() {
            editFood(originalIndex);
        });

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "delete-btn";
        deleteButton.addEventListener("click", function() {
            deleteFood(originalIndex);
        });

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);

        row.appendChild(nameCell);
        row.appendChild(categoryCell);
        row.appendChild(priceCell);
        row.appendChild(availabilityCell);
        row.appendChild(descriptionCell);
        row.appendChild(actionCell);

        foodTableBody.appendChild(row);

    });

}


// Edit Food
function editFood(index) {

    const food = foods[index];

    if (!food) return;

    foodName.value = food.name;
    foodCategory.value = food.category;
    foodPrice.value = food.price;
    foodAvailability.value = food.availability;
    foodDescription.value = food.description;

    editIndex.value = index;

    formTitle.textContent = "Update Food";
    submitBtn.textContent = "Update Food";

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });

}


// Delete Food
function deleteFood(index) {

    const confirmDelete = confirm(
        "Are you sure you want to delete this food?"
    );

    if (confirmDelete) {

        foods.splice(index, 1);

        saveFoods();
        displayFoods();

        resetForm();

        alert("Food deleted successfully!");

    }

}


// Search Food
searchFood.addEventListener("input", function() {

    const searchValue = searchFood.value.toLowerCase().trim();

    const filteredFoods = foods.filter(function(food) {

        return food.name.toLowerCase().includes(searchValue) ||
               food.category.toLowerCase().includes(searchValue);

    });

    displayFoods(filteredFoods);

});


// Clear and Reset Form
function resetForm() {

    foodForm.reset();

    editIndex.value = "";

    formTitle.textContent = "Add New Food";
    submitBtn.textContent = "Add Food";

}


// Logout Function
function logout() {

    const confirmLogout = confirm(
        "Are you sure you want to logout?"
    );

    if (confirmLogout) {

        window.location.href = "index.html";

    }

}


// Load records when page opens
loadFoods();

