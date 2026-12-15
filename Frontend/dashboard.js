
/* =================================
   CLOUD BITE ADMIN DASHBOARD
   JAVASCRIPT FUNCTIONS
================================= */

// 1. Logout Function
function logout() {

    let confirmLogout = confirm(
        "Are you sure you want to logout?"
    );

    if (confirmLogout) {

        alert("You have been logged out!");

        window.location.href = "index.html";

    }

}


// 2. View All Orders Function
function viewAllOrders() {

    alert(
        "Orders Management section will be connected soon!"
    );

}


// 3. Dashboard Welcome Message
function welcomeAdmin() {

    console.log("Welcome to Cloud Bite Admin Dashboard!");

}


// 4. Run Welcome Function
welcomeAdmin();
