// Get HTML elements
const riderForm = document.getElementById("riderForm");
const riderName = document.getElementById("riderName");
const riderEmail = document.getElementById("riderEmail");
const riderPhone = document.getElementById("riderPhone");
const vehicleType = document.getElementById("vehicleType");
const vehicleNumber = document.getElementById("vehicleNumber");
const riderStatus = document.getElementById("riderStatus");
const editIndex = document.getElementById("editIndex");

const ridersTableBody = document.getElementById("ridersTableBody");
const searchRider = document.getElementById("searchRider");
const emptyMessage = document.getElementById("emptyMessage");

// Load riders from localStorage
let riders = [];

try {
    const savedRiders = JSON.parse(localStorage.getItem("cloudBiteRiders"));
    riders = Array.isArray(savedRiders) ? savedRiders : [];
} catch (error) {
    riders = [];
}

// Save riders
function saveRiders() {
    localStorage.setItem("cloudBiteRiders", JSON.stringify(riders));
}

// Display riders
function displayRiders(list = riders) {
    ridersTableBody.innerHTML = "";

    list.forEach((rider) => {
        const row = document.createElement("tr");

        const values = [
            rider.name,
            rider.email,
            rider.phone,
            rider.vehicle,
            rider.vehicleNumber
        ];

        values.forEach((value) => {
            const cell = document.createElement("td");
            cell.textContent = value;
            row.appendChild(cell);
        });

        const statusCell = document.createElement("td");
        const statusBadge = document.createElement("span");

        statusBadge.textContent = rider.status;
        statusBadge.className =
            rider.status === "Active" ? "status active" : "status inactive";

        statusCell.appendChild(statusBadge);
        row.appendChild(statusCell);

        const actionCell = document.createElement("td");

        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "action-btn";
        editButton.addEventListener("click", () => {
            editRider(riders.indexOf(rider));
        });

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "action-btn delete-btn";
        deleteButton.addEventListener("click", () => {
            deleteRider(riders.indexOf(rider));
        });

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);
        row.appendChild(actionCell);

        ridersTableBody.appendChild(row);
    });

    emptyMessage.style.display = list.length === 0 ? "block" : "none";

    updateStats();
}

// Update statistics
function updateStats() {
    document.getElementById("totalRiders").textContent = riders.length;

    document.getElementById("activeRiders").textContent =
        riders.filter(rider => rider.status === "Active").length;

    document.getElementById("inactiveRiders").textContent =
        riders.filter(rider => rider.status === "Inactive").length;
}

// Clear form
function clearForm() {
    riderForm.reset();
    editIndex.value = "";
    document.getElementById("submitBtn").textContent = "Add Rider";
}

// Add or Update rider
riderForm.addEventListener("submit", function(event) {
    event.preventDefault();

    const name = riderName.value.trim();
    const email = riderEmail.value.trim().toLowerCase();
    const phone = riderPhone.value.trim();
    const vehicle = vehicleType.value;
    const number = vehicleNumber.value.trim();
    const status = riderStatus.value;

    if (!name || !email || !phone || !vehicle || !number) {
        alert("Please fill all fields.");
        return;
    }

    if (!/^\S+@\S+\.\S+$/.test(email)) {
        alert("Please enter a valid email.");
        return;
    }

    if (!/^[0-9+\-\s]{7,15}$/.test(phone)) {
        alert("Please enter a valid phone number.");
        return;
    }

    const duplicateEmail = riders.some((rider, index) =>
        rider.email.toLowerCase() === email &&
        index !== Number(editIndex.value)
    );

    if (duplicateEmail) {
        alert("This email already exists!");
        return;
    }

    const rider = {
        name,
        email,
        phone,
        vehicle,
        vehicleNumber: number,
        status
    };

    if (editIndex.value === "") {
        riders.push(rider);
        alert("Rider added successfully!");
    } else {
        riders[Number(editIndex.value)] = rider;
        alert("Rider updated successfully!");
    }

    saveRiders();
    displayRiders();
    clearForm();
});

// Edit rider
function editRider(index) {
    const rider = riders[index];

    riderName.value = rider.name;
    riderEmail.value = rider.email;
    riderPhone.value = rider.phone;
    vehicleType.value = rider.vehicle;
    vehicleNumber.value = rider.vehicleNumber;
    riderStatus.value = rider.status;

    editIndex.value = index;
    document.getElementById("submitBtn").textContent = "Update Rider";

    window.scrollTo({ top: 0, behavior: "smooth" });
}

// Delete rider
function deleteRider(index) {
    if (confirm("Are you sure you want to delete this rider?")) {
        riders.splice(index, 1);

        saveRiders();
        displayRiders();
        clearForm();

        alert("Rider deleted successfully!");
    }
}

// Search rider
searchRider.addEventListener("input", function() {
    const searchText = this.value.toLowerCase();

    const filteredRiders = riders.filter(rider =>
        rider.name.toLowerCase().includes(searchText) ||
        rider.email.toLowerCase().includes(searchText) ||
        rider.phone.includes(searchText)
    );

    displayRiders(filteredRiders);
});

// Clear button
document.getElementById("clearBtn").addEventListener("click", clearForm);

// Initial display
displayRiders();