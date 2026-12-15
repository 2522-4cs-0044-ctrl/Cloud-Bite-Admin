
// SHOW / HIDE PASSWORD

const passwordInput = document.getElementById("password");
const togglePassword = document.getElementById("togglePassword");

togglePassword.addEventListener("click", function () {

    if (passwordInput.type === "password") {
        passwordInput.type = "text";
        togglePassword.textContent = "Hide";
    } else {
        passwordInput.type = "password";
        togglePassword.textContent = "Show";
    }

});


// LOGIN FORM

const loginForm = document.getElementById("loginForm");
const message = document.getElementById("message");

loginForm.addEventListener("submit", function (event) {

    event.preventDefault();

    const email = document.getElementById("email").value.trim();
    const password = passwordInput.value.trim();

    if (email === "" || password === "") {
        message.style.color = "red";
        message.textContent = "Please enter your login details.";
        return;
    }

    message.style.color = "#E65100";

    message.textContent =
        "Login form is ready. Backend authentication will be connected next.";

});


// FORGOT PASSWORD

document.getElementById("forgotPassword").addEventListener("click", function (event) {

    event.preventDefault();

    message.style.color = "#E65100";
    message.textContent =
        "Password recovery will be available after backend integration.";

});


// GOOGLE LOGIN

document.getElementById("googleLogin").addEventListener("click", function () {

    message.style.color = "#E65100";
    message.textContent =
        "Google authentication will be configured later.";

});
