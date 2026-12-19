
// CLOUD BITE - PROMOTIONS MANAGEMENT

// Get HTML Elements
const promotionForm = document.getElementById("promotionForm");
const promoCode = document.getElementById("promoCode");
const discountType = document.getElementById("discountType");
const discountValue = document.getElementById("discountValue");
const minimumOrder = document.getElementById("minimumOrder");
const expiryDate = document.getElementById("expiryDate");
const promoStatus = document.getElementById("promoStatus");

const promotionTableBody = document.getElementById("promotionTableBody");
const searchPromotion = document.getElementById("searchPromotion");

const totalPromotions = document.getElementById("totalPromotions");
const activePromotions = document.getElementById("activePromotions");
const inactivePromotions = document.getElementById("inactivePromotions");

const editIndex = document.getElementById("editIndex");
const formTitle = document.getElementById("formTitle");
const saveButton = document.getElementById("saveButton");
const cancelButton = document.getElementById("cancelButton");

// Load Promotions from LocalStorage
let promotions = JSON.parse(
    localStorage.getItem("cloudBitePromotions")
) || [];

// Save Promotions to LocalStorage
function savePromotions() {
    localStorage.setItem(
        "cloudBitePromotions",
        JSON.stringify(promotions)
    );
}

// Update Summary Cards
function updateSummary() {
    totalPromotions.textContent = promotions.length;

    activePromotions.textContent = promotions.filter(
        promo => promo.status === "Active"
    ).length;

    inactivePromotions.textContent = promotions.filter(
        promo => promo.status === "Inactive"
    ).length;
}

// Display Promotions in Table
function displayPromotions(searchText = "") {

    promotionTableBody.innerHTML = "";

    const filteredPromotions = promotions.filter(promo =>
        promo.code.toLowerCase().includes(searchText.toLowerCase())
    );

    if (filteredPromotions.length === 0) {
        promotionTableBody.innerHTML = `
            <tr>
                <td colspan="7" class="empty-message">
                    No promotions found.
                </td>
            </tr>
        `;

        updateSummary();
        return;
    }

    filteredPromotions.forEach(promo => {

        // Find Original Index
        const index = promotions.indexOf(promo);

        const discount = promo.type === "Percentage"
            ? promo.value + "%"
            : "PKR " + promo.value;

        const statusClass = promo.status === "Active"
            ? "status-active"
            : "status-inactive";

        promotionTableBody.innerHTML += `
            <tr>
                <td>${promo.code}</td>
                <td>${promo.type}</td>
                <td>${discount}</td>
                <td>PKR ${promo.minimumOrder}</td>
                <td>${promo.expiryDate || "No Expiry"}</td>
                <td class="${statusClass}">${promo.status}</td>
                <td>
                    <button class="edit-btn" onclick="editPromotion(${index})">
                        Edit
                    </button>

                    <button class="delete-btn" onclick="deletePromotion(${index})">
                        Delete
                    </button>
                </td>
            </tr>
        `;
    });

    updateSummary();
}

// Add or Update Promotion
promotionForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const code = promoCode.value.trim().toUpperCase();
    const type = discountType.value;
    const value = Number(discountValue.value);
    const minimum = Number(minimumOrder.value);
    const expiry = expiryDate.value;
    const status = promoStatus.value;

    // Validate Promo Code
    if (!/^[A-Z0-9_-]+$/.test(code)) {
        alert("Promo code can contain only letters, numbers, _ and -.");
        return;
    }

    // Validate Discount Value
    if (!Number.isFinite(value) || value <= 0) {
        alert("Discount value must be greater than zero.");
        return;
    }

    if (type === "Percentage" && value > 100) {
        alert("Percentage discount cannot exceed 100%.");
        return;
    }

    if (!Number.isFinite(minimum) || minimum < 0) {
        alert("Minimum order amount cannot be negative.");
        return;
    }

    // Validate Expiry Date
    if (expiry && expiry < new Date().toLocaleDateString("en-CA")) {
        alert("Expiry date cannot be in the past.");
        return;
    }

    // Check Duplicate Promo Code
    const duplicate = promotions.some((promo, index) =>
        promo.code === code && index !== Number(editIndex.value)
    );

    if (duplicate) {
        alert("This promo code already exists!");
        return;
    }

    // Create Promotion Object
    const promotion = {
        code: code,
        type: type,
        value: value,
        minimumOrder: minimum,
        expiryDate: expiry,
        status: status
    };

    // Update Existing Promotion
    if (editIndex.value !== "") {

        promotions[Number(editIndex.value)] = promotion;

        alert("Promotion Updated Successfully!");

    } else {

        // Add New Promotion
        promotions.push(promotion);

        alert("Promotion Added Successfully!");
    }

    savePromotions();

    displayPromotions(searchPromotion.value);

    resetForm();
});

// Edit Promotion
function editPromotion(index) {

    const promo = promotions[index];

    promoCode.value = promo.code;
    discountType.value = promo.type;
    discountValue.value = promo.value;
    minimumOrder.value = promo.minimumOrder;
    expiryDate.value = promo.expiryDate;
    promoStatus.value = promo.status;

    editIndex.value = index;

    formTitle.textContent = "Update Promotion";
    saveButton.textContent = "Update Promotion";
    cancelButton.hidden = false;

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}

// Delete Promotion
function deletePromotion(index) {

    const confirmDelete = confirm(
        "Are you sure you want to delete this promotion?"
    );

    if (confirmDelete) {

        promotions.splice(index, 1);

        savePromotions();

        displayPromotions(searchPromotion.value);

        resetForm();

        alert("Promotion Deleted Successfully!");
    }
}

// Reset Form
function resetForm() {

    promotionForm.reset();

    editIndex.value = "";

    formTitle.textContent = "Add New Promotion";
    saveButton.textContent = "Add Promotion";

    cancelButton.hidden = true;
}

// Cancel Edit
cancelButton.addEventListener("click", function() {
    resetForm();
});

// Search Promotions
searchPromotion.addEventListener("input", function() {

    displayPromotions(searchPromotion.value);

});

// Initial Display
displayPromotions();
