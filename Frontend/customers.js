
// Get HTML Elements
const customerForm = document.getElementById("customerForm");

const customerName = document.getElementById("customerName");
const customerEmail = document.getElementById("customerEmail");
const customerPhone = document.getElementById("customerPhone");
const customerAddress = document.getElementById("customerAddress");
const customerStatus = document.getElementById("customerStatus");

const customersTableBody = document.getElementById("customersTableBody");
const searchCustomer = document.getElementById("searchCustomer");

const editIndex = document.getElementById("editIndex");
const formTitle = document.getElementById("formTitle");
const submitBtn = document.getElementById("submitBtn");
const emptyMessage = document.getElementById("emptyMessage");

// Store Customers
let customers = [];

// Load Customers from Local Storage
function loadCustomers() {
    try {
        const savedCustomers = localStorage.getItem("cloudBiteCustomers");
        const parsedCustomers = savedCustomers
            ? JSON.parse(savedCustomers)
            : [];

        customers = Array.isArray(parsedCustomers)
            ? parsedCustomers
            : [];
    } catch (error) {
        customers = [];
        console.error("Could not load customers:", error);
    }

    displayCustomers();
    updateStatistics();
}

// Save Customers
function saveCustomers() {
    localStorage.setItem(
        "cloudBiteCustomers",
        JSON.stringify(customers)
    );
}

// Add and Update Customer
customerForm.addEventListener("submit", function(event) {
    event.preventDefault();

    const name = customerName.value.trim();
    const email = customerEmail.value.trim();
    const phone = customerPhone.value.trim();
    const address = customerAddress.value.trim();
    const status = customerStatus.value;

    if (!name || !email || !phone || !address) {
        alert("Please fill all required fields!");
        return;
    }

    // Check duplicate email
    const duplicateEmail = customers.some((customer, index) => {
        return customer.email.toLowerCase() === email.toLowerCase()
            && index !== Number(editIndex.value);
    });

    if (duplicateEmail) {
        alert("This email is already registered!");
        return;
    }

    // Customer Object
    const customerData = {
        name: name,
        email: email,
        phone: phone,
        address: address,
        status: status
    };

    // Update Existing Customer
    if (editIndex.value !== "") {
        customers[Number(editIndex.value)] = customerData;
        alert("Customer updated successfully!");
    } else {
        // Add New Customer
        customers.push(customerData);
        alert("Customer added successfully!");
    }

    saveCustomers();
    displayCustomers();
    updateStatistics();
    resetForm();
});

// Display Customers
function displayCustomers(filteredCustomers = customers) {

    customersTableBody.innerHTML = "";

    if (filteredCustomers.length === 0) {
        emptyMessage.style.display = "block";
        return;
    }

    emptyMessage.style.display = "none";

    filteredCustomers.forEach(function(customer) {

        const originalIndex = customers.indexOf(customer);

        const row = document.createElement("tr");

        const numberCell = document.createElement("td");
        numberCell.textContent = originalIndex + 1;

        const nameCell = document.createElement("td");
        nameCell.textContent = customer.name;

        const emailCell = document.createElement("td");
        emailCell.textContent = customer.email;

        const phoneCell = document.createElement("td");
        phoneCell.textContent = customer.phone;

        const addressCell = document.createElement("td");
        addressCell.textContent = customer.address;

        // Customer Status
        const statusCell = document.createElement("td");
        const statusSpan = document.createElement("span");

        statusSpan.textContent = customer.status;

        statusSpan.className = customer.status === "Active"
            ? "status active-status"
            : "status inactive-status";

        statusCell.appendChild(statusSpan);

        // Action Buttons
        const actionCell = document.createElement("td");

        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "edit-btn";

        editButton.addEventListener("click", function() {
            editCustomer(originalIndex);
        });

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "delete-btn";

        deleteButton.addEventListener("click", function() {
            deleteCustomer(originalIndex);
        });

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);

        row.appendChild(numberCell);
        row.appendChild(nameCell);
        row.appendChild(emailCell);
        row.appendChild(phoneCell);
        row.appendChild(addressCell);
        row.appendChild(statusCell);
        row.appendChild(actionCell);

        customersTableBody.appendChild(row);
    });
}

// Edit Customer
function editCustomer(index) {

    const customer = customers[index];

    customerName.value = customer.name;
    customerEmail.value = customer.email;
    customerPhone.value = customer.phone;
    customerAddress.value = customer.address;
    customerStatus.value = customer.status;

    editIndex.value = index;

    formTitle.textContent = "Update Customer";
    submitBtn.textContent = "Update Customer";

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}

// Delete Customer
function deleteCustomer(index) {

    const confirmDelete = confirm(
        "Are you sure you want to delete this customer?"
    );

    if (confirmDelete) {

        customers.splice(index, 1);

        saveCustomers();
        displayCustomers();
        updateStatistics();
        resetForm();

        alert("Customer deleted successfully!");
    }
}

// Search Customers
searchCustomer.addEventListener("input", function() {

    const searchValue = searchCustomer.value.toLowerCase().trim();

    const filteredCustomers = customers.filter(function(customer) {

        return customer.name.toLowerCase().includes(searchValue) ||
            customer.email.toLowerCase().includes(searchValue) ||
            customer.phone.toLowerCase().includes(searchValue);
    });

    displayCustomers(filteredCustomers);
});

// Update Customer Statistics
function updateStatistics() {

    document.getElementById("totalCustomers").textContent =
        customers.length;

    document.getElementById("activeCustomers").textContent =
        customers.filter(customer => customer.status === "Active").length;

    document.getElementById("inactiveCustomers").textContent =
        customers.filter(customer => customer.status === "Inactive").length;
}

// Clear Form
function resetForm() {

    customerForm.reset();

    editIndex.value = "";

    formTitle.textContent = "Add New Customer";
    submitBtn.textContent = "Add Customer";
}

// Logout
function logout() {

    const confirmLogout = confirm("Are you sure you want to logout?");

    if (confirmLogout) {
        window.location.href = "index.html";
    }
}

// Load Customers when page opens
loadCustomers();
