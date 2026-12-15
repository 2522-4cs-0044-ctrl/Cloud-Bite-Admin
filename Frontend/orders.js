
// Sample Customer Orders
let orders = [
    {
        id: "CB001",
        customer: "Ali Ahmed",
        items: "Chicken Biryani x 2",
        total: 1200,
        date: "2026-12-15",
        status: "Pending"
    },
    {
        id: "CB002",
        customer: "Sara Khan",
        items: "Zinger Burger x 2",
        total: 1600,
        date: "2026-12-15",
        status: "Confirmed"
    },
    {
        id: "CB003",
        customer: "Ahmed Raza",
        items: "Beef Biryani x 1",
        total: 900,
        date: "2026-12-14",
        status: "Preparing"
    },
    {
        id: "CB004",
        customer: "Fatima Noor",
        items: "Pizza x 1",
        total: 1800,
        date: "2026-12-14",
        status: "Delivered"
    },
    {
        id: "CB005",
        customer: "Usman Ali",
        items: "Chicken Karahi x 1",
        total: 2200,
        date: "2026-12-13",
        status: "Ready"
    }
];

// Get HTML Elements
const ordersTableBody = document.getElementById("ordersTableBody");
const searchOrder = document.getElementById("searchOrder");
const statusFilter = document.getElementById("statusFilter");
const emptyMessage = document.getElementById("emptyMessage");

// Display Orders
function displayOrders(filteredOrders = orders) {

    ordersTableBody.innerHTML = "";

    if (filteredOrders.length === 0) {
        emptyMessage.style.display = "block";
        return;
    }

    emptyMessage.style.display = "none";

    filteredOrders.forEach(function(order) {

        const originalIndex = orders.indexOf(order);

        const row = document.createElement("tr");

        const orderId = document.createElement("td");
        orderId.textContent = order.id;

        const customer = document.createElement("td");
        customer.textContent = order.customer;

        const items = document.createElement("td");
        items.textContent = order.items;

        const total = document.createElement("td");
        total.textContent = "Rs. " + order.total;

        const date = document.createElement("td");
        date.textContent = order.date;

        // Order Status
        const statusCell = document.createElement("td");
        const statusSpan = document.createElement("span");

        statusSpan.textContent = order.status;
        statusSpan.className =
            "status status-" + order.status.toLowerCase().replaceAll(" ", "-");

        statusCell.appendChild(statusSpan);

        // Action Buttons
        const actionCell = document.createElement("td");

        const updateButton = document.createElement("button");
        updateButton.textContent = "Update";
        updateButton.className = "action-btn update-btn";

        updateButton.addEventListener("click", function() {
            updateOrderStatus(originalIndex);
        });

        const cancelButton = document.createElement("button");
        cancelButton.textContent = "Cancel";
        cancelButton.className = "action-btn cancel-btn";

        cancelButton.addEventListener("click", function() {
            cancelOrder(originalIndex);
        });

        actionCell.appendChild(updateButton);
        actionCell.appendChild(cancelButton);

        row.appendChild(orderId);
        row.appendChild(customer);
        row.appendChild(items);
        row.appendChild(total);
        row.appendChild(date);
        row.appendChild(statusCell);
        row.appendChild(actionCell);

        ordersTableBody.appendChild(row);
    });
}

// Update Order Status
function updateOrderStatus(index) {

    const statuses = [
        "Pending",
        "Confirmed",
        "Preparing",
        "Ready",
        "Out for Delivery",
        "Delivered"
    ];

    const currentStatus = orders[index].status;
    const currentIndex = statuses.indexOf(currentStatus);

    if (currentStatus === "Cancelled") {
        alert("Cancelled orders cannot be updated!");
        return;
    }

    if (currentStatus === "Delivered") {
        alert("This order is already delivered!");
        return;
    }

    const nextStatus = statuses[currentIndex + 1];

    const confirmUpdate = confirm(
        "Change order " + orders[index].id +
        " from " + currentStatus + " to " + nextStatus + "?"
    );

    if (confirmUpdate) {
        orders[index].status = nextStatus;

        displayOrders();
        updateStatistics();

        alert("Order status updated to " + nextStatus);
    }
}

// Cancel Order
function cancelOrder(index) {

    if (orders[index].status === "Delivered") {
        alert("Delivered orders cannot be cancelled!");
        return;
    }

    if (orders[index].status === "Cancelled") {
        alert("This order is already cancelled!");
        return;
    }

    const confirmCancel = confirm(
        "Are you sure you want to cancel order " + orders[index].id + "?"
    );

    if (confirmCancel) {
        orders[index].status = "Cancelled";

        displayOrders();
        updateStatistics();

        alert("Order cancelled successfully!");
    }
}

// Search Orders
searchOrder.addEventListener("input", function() {
    filterOrders();
});

// Filter Orders by Status
statusFilter.addEventListener("change", function() {
    filterOrders();
});

// Apply Search and Filter Together
function filterOrders() {

    const searchValue = searchOrder.value.toLowerCase().trim();
    const selectedStatus = statusFilter.value;

    const filteredOrders = orders.filter(function(order) {

        const matchesSearch =
            order.id.toLowerCase().includes(searchValue) ||
            order.customer.toLowerCase().includes(searchValue);

        const matchesStatus =
            selectedStatus === "All" ||
            order.status === selectedStatus;

        return matchesSearch && matchesStatus;
    });

    displayOrders(filteredOrders);
}

// Update Statistics
function updateStatistics() {

    document.getElementById("totalOrders").textContent =
        orders.length;

    document.getElementById("pendingOrders").textContent =
        orders.filter(order => order.status === "Pending").length;

    document.getElementById("preparingOrders").textContent =
        orders.filter(order => order.status === "Preparing").length;

    document.getElementById("deliveredOrders").textContent =
        orders.filter(order => order.status === "Delivered").length;
}

// Logout
function logout() {

    const confirmLogout = confirm("Are you sure you want to logout?");

    if (confirmLogout) {
        window.location.href = "index.html";
    }
}

// Load Orders
displayOrders();
updateStatistics();
