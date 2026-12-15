
// Get HTML elements
const categoryForm = document.getElementById("categoryForm");

const categoryName = document.getElementById("categoryName");
const categoryDescription = document.getElementById("categoryDescription");
const categoryStatus = document.getElementById("categoryStatus");

const categoryTableBody = document.getElementById("categoryTableBody");
const searchCategory = document.getElementById("searchCategory");

const editIndex = document.getElementById("editIndex");
const formTitle = document.getElementById("formTitle");
const submitBtn = document.getElementById("submitBtn");
const emptyMessage = document.getElementById("emptyMessage");

// Store categories
let categories = [];

// Load categories from browser storage
function loadCategories() {
    try {
        const savedCategories = localStorage.getItem("cloudBiteCategories");
        const parsedCategories = savedCategories
            ? JSON.parse(savedCategories)
            : [];

        categories = Array.isArray(parsedCategories)
            ? parsedCategories
            : [];
    } catch (error) {
        categories = [];
        console.error("Could not load categories:", error);
    }

    displayCategories();
}

// Save categories in browser storage
function saveCategories() {
    localStorage.setItem(
        "cloudBiteCategories",
        JSON.stringify(categories)
    );
}

// Add and Update Category
categoryForm.addEventListener("submit", function(event) {
    event.preventDefault();

    const name = categoryName.value.trim();
    const description = categoryDescription.value.trim();
    const status = categoryStatus.value;

    if (name === "") {
        alert("Please enter category name!");
        return;
    }

    // Check duplicate category names
    const duplicate = categories.some((category, index) => {
        return category.name.toLowerCase() === name.toLowerCase()
            && index !== Number(editIndex.value);
    });

    if (duplicate) {
        alert("This category already exists!");
        return;
    }

    const categoryData = {
        name: name,
        description: description,
        status: status
    };

    // Update existing category
    if (editIndex.value !== "") {
        categories[Number(editIndex.value)] = categoryData;
        alert("Category updated successfully!");
    } else {
        // Add new category
        categories.push(categoryData);
        alert("Category added successfully!");
    }

    saveCategories();
    displayCategories();
    resetForm();
});

// Display Categories
function displayCategories(filteredCategories = categories) {
    categoryTableBody.innerHTML = "";

    if (filteredCategories.length === 0) {
        emptyMessage.style.display = "block";
        return;
    }

    emptyMessage.style.display = "none";

    filteredCategories.forEach(function(category) {
        const originalIndex = categories.indexOf(category);

        const row = document.createElement("tr");

        const numberCell = document.createElement("td");
        numberCell.textContent = originalIndex + 1;

        const nameCell = document.createElement("td");
        nameCell.textContent = category.name;

        const descriptionCell = document.createElement("td");
        descriptionCell.textContent = category.description || "-";

        const statusCell = document.createElement("td");
        const statusSpan = document.createElement("span");

        statusSpan.textContent = category.status;
        statusSpan.className = category.status === "Active"
            ? "status active-status"
            : "status inactive-status";

        statusCell.appendChild(statusSpan);

        const actionCell = document.createElement("td");

        // Edit Button
        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "edit-btn";
        editButton.addEventListener("click", function() {
            editCategory(originalIndex);
        });

        // Delete Button
        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "delete-btn";
        deleteButton.addEventListener("click", function() {
            deleteCategory(originalIndex);
        });

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);

        row.appendChild(numberCell);
        row.appendChild(nameCell);
        row.appendChild(descriptionCell);
        row.appendChild(statusCell);
        row.appendChild(actionCell);

        categoryTableBody.appendChild(row);
    });
}

// Edit Category
function editCategory(index) {
    const category = categories[index];

    categoryName.value = category.name;
    categoryDescription.value = category.description;
    categoryStatus.value = category.status;

    editIndex.value = index;

    formTitle.textContent = "Update Category";
    submitBtn.textContent = "Update Category";

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}

// Delete Category
function deleteCategory(index) {
    const confirmDelete = confirm(
        "Are you sure you want to delete this category?"
    );

    if (confirmDelete) {
        categories.splice(index, 1);

        saveCategories();
        displayCategories();
        resetForm();

        alert("Category deleted successfully!");
    }
}

// Search Category
searchCategory.addEventListener("input", function() {
    const searchValue = searchCategory.value.toLowerCase().trim();

    const filteredCategories = categories.filter(function(category) {
        return category.name.toLowerCase().includes(searchValue);
    });

    displayCategories(filteredCategories);
});

// Clear Form
function resetForm() {
    categoryForm.reset();
    editIndex.value = "";

    formTitle.textContent = "Add New Category";
    submitBtn.textContent = "Add Category";
}

// Logout
function logout() {
    const confirmLogout = confirm("Are you sure you want to logout?");

    if (confirmLogout) {
        window.location.href = "index.html";
    }
}

// Load data when page opens
loadCategories();
