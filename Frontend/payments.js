
// CLOUD BITE - PAYMENT MANAGEMENT

// Get HTML Elements
const paymentForm = document.getElementById("paymentForm");

const paymentId = document.getElementById("paymentId");
const orderId = document.getElementById("orderId");
const customerName = document.getElementById("customerName");
const amount = document.getElementById("amount");
const paymentMethod = document.getElementById("paymentMethod");
const paymentStatus = document.getElementById("paymentStatus");

const paymentTableBody = document.getElementById("paymentTableBody");
const searchPayment = document.getElementById("searchPayment");
const statusFilter = document.getElementById("statusFilter");

const totalPayments = document.getElementById("totalPayments");
const paidPayments = document.getElementById("paidPayments");
const pendingPayments = document.getElementById("pendingPayments");
const totalRevenue = document.getElementById("totalRevenue");

const editIndex = document.getElementById("editIndex");
const formTitle = document.getElementById("formTitle");
const saveButton = document.getElementById("saveButton");
const cancelButton = document.getElementById("cancelButton");

// Load Payments from LocalStorage
let payments = JSON.parse(
    localStorage.getItem("cloudBitePayments")
) || [];

// Save Payments to LocalStorage
function savePayments() {

    localStorage.setItem(
        "cloudBitePayments",
        JSON.stringify(payments)
    );
}

// Update Summary Cards
function updateSummary() {

    totalPayments.textContent = payments.length;

    const paid = payments.filter(
        payment => payment.status === "Paid"
    );

    const pending = payments.filter(
        payment => payment.status === "Pending"
    );

    paidPayments.textContent = paid.length;
    pendingPayments.textContent = pending.length;

    // Calculate Revenue from Paid Payments Only
    const revenue = paid.reduce(
        (total, payment) => total + Number(payment.amount),
        0
    );

    totalRevenue.textContent =
        "PKR " + revenue.toLocaleString("en-PK");
}

// Display Payments in Table
function displayPayments() {

    paymentTableBody.innerHTML = "";

    const searchText = searchPayment.value.toLowerCase();
    const selectedStatus = statusFilter.value;

    const filteredPayments = payments.filter(payment => {

        const matchesSearch =
            payment.customer.toLowerCase().includes(searchText) ||
            String(payment.paymentId).includes(searchText);

        const matchesStatus =
            selectedStatus === "All" ||
            payment.status === selectedStatus;

        return matchesSearch && matchesStatus;
    });

    if (filteredPayments.length === 0) {

        paymentTableBody.innerHTML = `
            <tr>
                <td colspan="7" class="empty-message">
                    No payment records found.
                </td>
            </tr>
        `;

        updateSummary();
        return;
    }

    filteredPayments.forEach(payment => {

        const index = payments.indexOf(payment);

        const statusClass =
            "status-" + payment.status.toLowerCase();

        paymentTableBody.innerHTML += `
            <tr>
                <td>${payment.paymentId}</td>
                <td>${payment.orderId}</td>
                <td>${payment.customer}</td>
                <td>PKR ${Number(payment.amount).toLocaleString("en-PK")}</td>
                <td>${payment.method}</td>
                <td class="${statusClass}">${payment.status}</td>

                <td>
                    <button
                        class="edit-btn"
                        onclick="editPayment(${index})">
                        Edit
                    </button>

                    <button
                        class="delete-btn"
                        onclick="deletePayment(${index})">
                        Delete
                    </button>
                </td>
            </tr>
        `;
    });

    updateSummary();
}

// Add or Update Payment
paymentForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const id = Number(paymentId.value);
    const order = Number(orderId.value);
    const customer = customerName.value.trim();
    const paymentAmount = Number(amount.value);
    const method = paymentMethod.value;
    const status = paymentStatus.value;

    // Validate Payment ID
    if (!Number.isInteger(id) || id <= 0) {
        alert("Please enter a valid Payment ID.");
        return;
    }

    // Validate Order ID
    if (!Number.isInteger(order) || order <= 0) {
        alert("Please enter a valid Order ID.");
        return;
    }

    // Validate Customer Name
    if (!customer) {
        alert("Customer name is required.");
        return;
    }

    // Validate Amount
    if (!Number.isFinite(paymentAmount) || paymentAmount <= 0) {
        alert("Payment amount must be greater than zero.");
        return;
    }

    // Check Duplicate Payment ID
 const duplicate = payments.some((payment, index) =>
    Number(payment.paymentId) === id &&
    (editIndex.value === "" || index !== Number(editIndex.value))
    );

    if (duplicate) {
        alert("This Payment ID already exists!");
        return;
    }

    // Create Payment Object
    const payment = {
        paymentId: id,
        orderId: order,
        customer: customer,
        amount: paymentAmount,
        method: method,
        status: status
    };

    // Update Existing Payment
    if (editIndex.value !== "") {

        payments[Number(editIndex.value)] = payment;

        alert("Payment Updated Successfully!");

    } else {

        // Add New Payment
        payments.push(payment);

        alert("Payment Added Successfully!");
    }

    savePayments();

    displayPayments();

    resetForm();
});

// Edit Payment
function editPayment(index) {

    const payment = payments[index];

    paymentId.value = payment.paymentId;
    orderId.value = payment.orderId;
    customerName.value = payment.customer;
    amount.value = payment.amount;
    paymentMethod.value = payment.method;
    paymentStatus.value = payment.status;

    editIndex.value = index;

    formTitle.textContent = "Update Payment";
    saveButton.textContent = "Update Payment";

    cancelButton.hidden = false;

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}

// Delete Payment
function deletePayment(index) {

    const confirmDelete = confirm(
        "Are you sure you want to delete this payment?"
    );

    if (confirmDelete) {

        payments.splice(index, 1);

        savePayments();

        displayPayments();

        resetForm();

        alert("Payment Deleted Successfully!");
    }
}

// Reset Payment Form
function resetForm() {

    paymentForm.reset();

    editIndex.value = "";

    formTitle.textContent = "Add New Payment";
    saveButton.textContent = "Add Payment";

    cancelButton.hidden = true;
}

// Cancel Edit
cancelButton.addEventListener("click", function() {

    resetForm();

});

// Search Payments
searchPayment.addEventListener("input", function() {

    displayPayments();

});

// Filter Payments by Status
statusFilter.addEventListener("change", function() {

    displayPayments();

});

// Initial Display
displayPayments();
