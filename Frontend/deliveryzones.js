
// ======================================
// CLOUD BITE - DELIVERY ZONES JAVASCRIPT
// ======================================

// Get form elements
const zoneForm = document.getElementById("zoneForm");
const zoneName = document.getElementById("zoneName");
const zoneArea = document.getElementById("zoneArea");
const deliveryCharges = document.getElementById("deliveryCharges");
const zoneStatus = document.getElementById("zoneStatus");

// Get table and button elements
const zoneTableBody = document.getElementById("zoneTableBody");
const submitButton = document.getElementById("submitButton");
const cancelButton = document.getElementById("cancelButton");
const formHeading = document.getElementById("formHeading");
const searchZone = document.getElementById("searchZone");

// Get summary card elements
const totalZones = document.getElementById("totalZones");
const activeZones = document.getElementById("activeZones");
const inactiveZones = document.getElementById("inactiveZones");

// Load delivery zones from localStorage
let deliveryZones = JSON.parse(
    localStorage.getItem("cloudBiteDeliveryZones")
) || [];

// Store the ID of the zone currently being edited
let editingZoneID = null;


// ======================================
// SAVE DELIVERY ZONES
// ======================================

function saveZones() {

    // Save all zones in browser localStorage
    localStorage.setItem(
        "cloudBiteDeliveryZones",
        JSON.stringify(deliveryZones)
    );
}


// ======================================
// DISPLAY DELIVERY ZONES
// ======================================

function displayZones(zones = deliveryZones) {

    // Clear previous table records
    zoneTableBody.innerHTML = "";

    // Display total zones
    totalZones.textContent = deliveryZones.length;

    // Count active zones
    activeZones.textContent = deliveryZones.filter(
        zone => zone.status === "Active"
    ).length;

    // Count inactive zones
    inactiveZones.textContent = deliveryZones.filter(
        zone => zone.status === "Inactive"
    ).length;

    // Show message if no records exist
    if (zones.length === 0) {

        document.getElementById("emptyMessage").style.display = "block";

        return;
    }

    // Hide empty message when records are available
    document.getElementById("emptyMessage").style.display = "none";

    // Display each delivery zone
    zones.forEach(zone => {

        // Create a new table row
        const row = document.createElement("tr");

        // Create table cells safely
        const values = [
            zone.id,
            zone.name,
            zone.area,
            "PKR " + Number(zone.charges).toLocaleString("en-PK"),
            zone.status
        ];

        // Add each value to its own cell
        values.forEach(value => {

            const cell = document.createElement("td");

            cell.textContent = value;

            row.appendChild(cell);
        });

        // Create actions cell
        const actionsCell = document.createElement("td");

        // Create Edit button
        const editButton = document.createElement("button");

        editButton.textContent = "Edit";
        editButton.className = "edit-btn";

        // Open zone record for editing
        editButton.addEventListener("click", function () {
            editZone(zone.id);
        });

        // Create Delete button
        const deleteButton = document.createElement("button");

        deleteButton.textContent = "Delete";
        deleteButton.className = "delete-btn";

        // Delete selected zone
        deleteButton.addEventListener("click", function () {
            deleteZone(zone.id);
        });

        // Add buttons to actions cell
        actionsCell.appendChild(editButton);
        actionsCell.appendChild(deleteButton);

        // Add actions cell to table row
        row.appendChild(actionsCell);

        // Add row to table
        zoneTableBody.appendChild(row);
    });
}


// ======================================
// ADD OR UPDATE DELIVERY ZONE
// ======================================

zoneForm.addEventListener("submit", function (event) {

    // Stop page from refreshing
    event.preventDefault();

    // Get form values
    const name = zoneName.value.trim();
    const area = zoneArea.value.trim();
    const charges = Number(deliveryCharges.value);
    const status = zoneStatus.value;

    // Validate zone name and area
    if (name === "" || area === "") {

        alert("Please enter zone name and area!");

        return;
    }

    // Validate delivery charges
    if (!Number.isFinite(charges) || charges < 0) {

        alert("Delivery charges cannot be negative!");

        return;
    }

    // Check whether user is updating an existing zone
    if (editingZoneID !== null) {

        // Find selected zone
        const zone = deliveryZones.find(
            item => item.id === editingZoneID
        );

        // Update existing zone information
        if (zone) {

            zone.name = name;
            zone.area = area;
            zone.charges = charges;
            zone.status = status;

            alert("Delivery Zone Updated Successfully!");
        }

        // Reset editing mode
        editingZoneID = null;

        // Restore form heading and button
        formHeading.textContent = "Add New Delivery Zone";
        submitButton.textContent = "Add Delivery Zone";
        cancelButton.style.display = "none";

    } else {

        // Generate a new zone ID
        const newID = deliveryZones.length > 0
            ? Math.max(...deliveryZones.map(zone => Number(zone.id))) + 1
            : 601;

        // Create new delivery zone object
        const newZone = {
            id: newID,
            name: name,
            area: area,
            charges: charges,
            status: status
        };

        // Add new zone to array
        deliveryZones.push(newZone);

        alert("Delivery Zone Added Successfully!");
    }

    // Save updated records
    saveZones();

    // Refresh delivery zones table
    displayZones();

    // Clear form fields
    zoneForm.reset();
});


// ======================================
// EDIT DELIVERY ZONE
// ======================================

function editZone(id) {

    // Find selected zone
    const zone = deliveryZones.find(
        item => item.id === id
    );

    // Stop if zone is not found
    if (!zone) {

        alert("Delivery Zone Not Found!");

        return;
    }

    // Store selected zone ID
    editingZoneID = id;

    // Fill form with existing information
    zoneName.value = zone.name;
    zoneArea.value = zone.area;
    deliveryCharges.value = zone.charges;
    zoneStatus.value = zone.status;

    // Change form heading
    formHeading.textContent = "Update Delivery Zone";

    // Change submit button text
    submitButton.textContent = "Update Delivery Zone";

    // Show cancel button
    cancelButton.style.display = "inline-block";

    // Scroll to form
    zoneForm.scrollIntoView({
        behavior: "smooth",
        block: "center"
    });
}


// ======================================
// CANCEL EDITING
// ======================================

cancelButton.addEventListener("click", function () {

    // Exit editing mode
    editingZoneID = null;

    // Clear form fields
    zoneForm.reset();

    // Restore original heading
    formHeading.textContent = "Add New Delivery Zone";

    // Restore original button text
    submitButton.textContent = "Add Delivery Zone";

    // Hide cancel button
    cancelButton.style.display = "none";
});


// ======================================
// DELETE DELIVERY ZONE
// ======================================

function deleteZone(id) {

    // Ask user for confirmation
    const confirmDelete = confirm(
        "Are you sure you want to delete this delivery zone?"
    );

    // Delete only if user confirms
    if (confirmDelete) {

        // Remove selected zone from array
        deliveryZones = deliveryZones.filter(
            zone => zone.id !== id
        );

        // Save updated records
        saveZones();

        // Refresh table and summary cards
        displayZones();

        // Show success message
        alert("Delivery Zone Deleted Successfully!");
    }
}


// ======================================
// SEARCH DELIVERY ZONES
// ======================================

searchZone.addEventListener("input", function () {

    // Get search text
    const searchText = searchZone.value.toLowerCase();

    // Filter zones by ID, name, area or status
    const filteredZones = deliveryZones.filter(zone => {

        return (
            String(zone.id).toLowerCase().includes(searchText) ||
            zone.name.toLowerCase().includes(searchText) ||
            zone.area.toLowerCase().includes(searchText) ||
            zone.status.toLowerCase().includes(searchText)
        );
    });

    // Display matching records
    displayZones(filteredZones);
});


// ======================================
// INITIAL PAGE DISPLAY
// ======================================

// Display saved delivery zones when page opens
displayZones();

