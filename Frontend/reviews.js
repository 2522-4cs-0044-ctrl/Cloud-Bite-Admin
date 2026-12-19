
// CLOUD BITE - REVIEWS & FEEDBACK MANAGEMENT

// Get HTML Elements
const reviewForm = document.getElementById("reviewForm");

const reviewId = document.getElementById("reviewId");
const customerName = document.getElementById("customerName");
const foodName = document.getElementById("foodName");
const rating = document.getElementById("rating");
const comment = document.getElementById("comment");
const reviewStatus = document.getElementById("reviewStatus");

const reviewTableBody = document.getElementById("reviewTableBody");

const searchReview = document.getElementById("searchReview");
const ratingFilter = document.getElementById("ratingFilter");
const statusFilter = document.getElementById("statusFilter");

const totalReviews = document.getElementById("totalReviews");
const averageRating = document.getElementById("averageRating");
const positiveReviews = document.getElementById("positiveReviews");
const negativeReviews = document.getElementById("negativeReviews");

const editIndex = document.getElementById("editIndex");
const formTitle = document.getElementById("formTitle");
const saveButton = document.getElementById("saveButton");
const cancelButton = document.getElementById("cancelButton");

// Load Reviews from LocalStorage
let reviews = JSON.parse(
    localStorage.getItem("cloudBiteReviews")
) || [];

// Save Reviews to LocalStorage
function saveReviews() {

    localStorage.setItem(
        "cloudBiteReviews",
        JSON.stringify(reviews)
    );
}

// Update Summary Cards
function updateSummary() {

    totalReviews.textContent = reviews.length;

    // Calculate Average Rating
    if (reviews.length === 0) {

        averageRating.textContent = "0.0 ★";

    } else {

        const totalRating = reviews.reduce(
            (total, review) => total + Number(review.rating),
            0
        );

        const average = totalRating / reviews.length;

        averageRating.textContent = average.toFixed(1) + " ★";
    }

    // Positive Reviews (4 or 5 Stars)
    positiveReviews.textContent = reviews.filter(
        review => Number(review.rating) >= 4
    ).length;

    // Negative Reviews (1 or 2 Stars)
    negativeReviews.textContent = reviews.filter(
        review => Number(review.rating) <= 2
    ).length;
}

// Display Reviews in Table
function displayReviews() {

    reviewTableBody.innerHTML = "";

    const searchText = searchReview.value.toLowerCase();
    const selectedRating = ratingFilter.value;
    const selectedStatus = statusFilter.value;

    // Search and Filter Reviews
    const filteredReviews = reviews.filter(review => {

        const matchesSearch =
            review.customer.toLowerCase().includes(searchText) ||
            review.food.toLowerCase().includes(searchText);

        const matchesRating =
            selectedRating === "All" ||
            Number(review.rating) === Number(selectedRating);

        const matchesStatus =
            selectedStatus === "All" ||
            review.status === selectedStatus;

        return matchesSearch && matchesRating && matchesStatus;
    });

    // Empty Table Message
    if (filteredReviews.length === 0) {

        reviewTableBody.innerHTML = `
            <tr>
                <td colspan="7" class="empty-message">
                    No reviews found.
                </td>
            </tr>
        `;

        updateSummary();
        return;
    }

    // Add Reviews to Table
    filteredReviews.forEach(review => {

        const index = reviews.indexOf(review);

        const stars = "★".repeat(Number(review.rating)) +
                      "☆".repeat(5 - Number(review.rating));

        const statusClass =
            "status-" + review.status.toLowerCase();

        // Safely display user-entered text
        const escapeHTML = value => String(value).replace(
            /[&<>"']/g,
            character => ({
                "&": "&amp;",
                "<": "&lt;",
                ">": "&gt;",
                '"': "&quot;",
                "'": "&#39;"
            })[character]
        );

        reviewTableBody.innerHTML += `
            <tr>
                <td>${escapeHTML(review.reviewId)}</td>
                <td>${escapeHTML(review.customer)}</td>
                <td>${escapeHTML(review.food)}</td>
                <td class="rating-stars">${stars}</td>
                <td>${escapeHTML(review.comment)}</td>
                <td class="${statusClass}">
                    ${escapeHTML(review.status)}
                </td>
                <td>
                    <button
                        class="edit-btn"
                        onclick="editReview(${index})">
                        Edit
                    </button>

                    <button
                        class="delete-btn"
                        onclick="deleteReview(${index})">
                        Delete
                    </button>
                </td>
            </tr>
        `;
    });

    updateSummary();
}

// Add or Update Review
reviewForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const id = Number(reviewId.value);
    const customer = customerName.value.trim();
    const food = foodName.value.trim();
    const reviewRating = Number(rating.value);
    const feedback = comment.value.trim();
    const status = reviewStatus.value;

    // Validate Review ID
    if (!Number.isInteger(id) || id <= 0) {

        alert("Please enter a valid Review ID.");
        return;
    }

    // Validate Customer Name
    if (!customer) {

        alert("Customer name is required.");
        return;
    }

    // Validate Food Name
    if (!food) {

        alert("Food name is required.");
        return;
    }

    // Validate Rating
    if (!Number.isInteger(reviewRating) ||
        reviewRating < 1 ||
        reviewRating > 5) {

        alert("Rating must be between 1 and 5.");
        return;
    }

    // Validate Feedback
    if (!feedback) {

        alert("Customer feedback is required.");
        return;
    }

    // Check Duplicate Review ID
    const duplicate = reviews.some((review, index) =>
        Number(review.reviewId) === id &&
        (editIndex.value === "" ||
         index !== Number(editIndex.value))
    );

    if (duplicate) {

        alert("This Review ID already exists!");
        return;
    }

    // Create Review Object
    const review = {
        reviewId: id,
        customer: customer,
        food: food,
        rating: reviewRating,
        comment: feedback,
        status: status
    };

    // Update Existing Review
    if (editIndex.value !== "") {

        reviews[Number(editIndex.value)] = review;

        alert("Review Updated Successfully!");

    } else {

        // Add New Review
        reviews.push(review);

        alert("Review Added Successfully!");
    }

    saveReviews();

    displayReviews();

    resetForm();
});

// Edit Review
function editReview(index) {

    const review = reviews[index];

    reviewId.value = review.reviewId;
    customerName.value = review.customer;
    foodName.value = review.food;
    rating.value = review.rating;
    comment.value = review.comment;
    reviewStatus.value = review.status;

    editIndex.value = index;

    formTitle.textContent = "Update Customer Review";
    saveButton.textContent = "Update Review";

    cancelButton.hidden = false;

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}

// Delete Review
function deleteReview(index) {

    const confirmDelete = confirm(
        "Are you sure you want to delete this review?"
    );

    if (confirmDelete) {

        reviews.splice(index, 1);

        saveReviews();

        displayReviews();

        resetForm();

        alert("Review Deleted Successfully!");
    }
}

// Reset Form
function resetForm() {

    reviewForm.reset();

    editIndex.value = "";

    formTitle.textContent = "Add Customer Review";
    saveButton.textContent = "Add Review";

    cancelButton.hidden = true;
}

// Cancel Edit
cancelButton.addEventListener("click", function() {

    resetForm();

});

// Search Reviews
searchReview.addEventListener("input", function() {

    displayReviews();

});

// Filter by Rating
ratingFilter.addEventListener("change", function() {

    displayReviews();

});

// Filter by Status
statusFilter.addEventListener("change", function() {

    displayReviews();

});

// Initial Display
displayReviews();
