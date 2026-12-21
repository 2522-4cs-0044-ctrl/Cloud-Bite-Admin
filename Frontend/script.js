
// PASSWORD SHOW / HIDE
const passwordInput = document.getElementById("password");
const togglePassword = document.getElementById("togglePassword");

if (togglePassword) {
    togglePassword.addEventListener("click", function () {
        if (passwordInput.type === "password") {
            passwordInput.type = "text";
            togglePassword.textContent = "Hide";
        } else {
            passwordInput.type = "password";
            togglePassword.textContent = "Show";
        }
    });
}

// LOGIN FORM
const loginForm = document.getElementById("loginForm");
const message = document.getElementById("message");

loginForm.addEventListener("submit", function (event) {
    event.preventDefault();

    const email = document.getElementById("email").value.trim();
    const password = passwordInput.value.trim();

    if (email === "admin@cloudbite.com" && password === "CloudBite123") {
        message.style.color = "green";
        message.textContent = "Login Successful!";

        window.location.href = "dashboard.html";
    } else {
        message.style.color = "red";
        message.textContent = "Invalid Email or Password!";
    }
});

// FORGOT PASSWORD
const forgotPassword = document.getElementById("forgotPassword");

if (forgotPassword) {
    forgotPassword.addEventListener("click", function (event) {
        event.preventDefault();
        message.style.color = "#E65100";
        message.textContent = "Password recovery will be available later.";
    });
}

// GOOGLE LOGIN
const googleLogin = document.getElementById("googleLogin");

if (googleLogin) {
    googleLogin.addEventListener("click", function () {
        message.style.color = "#E65100";
        message.textContent = "Google authentication will be configured later.";
    });
}
