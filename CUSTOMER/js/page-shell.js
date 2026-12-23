if (sessionStorage.getItem("cloudBiteLoggedIn") !== "true") {
    window.location.href = "login.html";
}

function logoutCustomer() {
    sessionStorage.removeItem("cloudBiteLoggedIn");
    sessionStorage.removeItem("cloudBitePhone");
    localStorage.removeItem("cloudBiteProfile");
    window.location.href = "login.html";
}

function refreshCartCount() {
    const cart = JSON.parse(localStorage.getItem("cloudBiteCart")) || [];
    const count = cart.reduce((total, item) => total + item.quantity, 0);

    document.querySelectorAll("[data-cart-count]").forEach(badge => {
        badge.textContent = count > 0 ? count : "";
    });
}

function createProfileMenu() {
    const nav = document.querySelector("[data-site-nav]");
    if (!nav) return;

    nav.querySelectorAll(
        '[data-page="my-meal-plan"], [data-page="cart"], ' +
        '[data-page="orders"], [data-page="profile"]'
    ).forEach(link => link.remove());

    nav.querySelectorAll('a[href="login.html"]').forEach(link => link.remove());

    const profileMenu = document.createElement("div");
    profileMenu.className = "profile-menu";
    profileMenu.innerHTML = `
        <button type="button" class="profile-icon" aria-label="Open account menu"
            aria-expanded="false">
            <svg viewBox="0 0 24 24" aria-hidden="true">
                <path d="M12 12a4.2 4.2 0 1 0 0-8.4A4.2 4.2 0 0 0 12 12Zm0 2.1c-4.1 0-7.5 2.2-7.5 5v1.2h15v-1.2c0-2.8-3.4-5-7.5-5Z"/>
            </svg>
        </button>
        <div class="profile-dropdown">
            <p>MY ACCOUNT</p>
            <a href="profile.html">My Profile</a>
            <a href="my-meal-plan.html">My Meal Plan</a>
            <a href="cart.html">My Cart</a>
            <a href="orders.html">My Orders</a>
            <a href="login.html" onclick="logoutCustomer(); return false;">Logout</a>
        </div>
    `;

    nav.appendChild(profileMenu);

    const button = profileMenu.querySelector(".profile-icon");
    button.addEventListener("click", function () {
        const expanded = button.getAttribute("aria-expanded") === "true";
        button.setAttribute("aria-expanded", String(!expanded));
        profileMenu.classList.toggle("open", !expanded);
    });

    document.addEventListener("click", function (event) {
        if (!profileMenu.contains(event.target)) {
            profileMenu.classList.remove("open");
            button.setAttribute("aria-expanded", "false");
        }
    });
}

function addPageHeroImage() {
    const hero = document.querySelector(".page-hero");
    if (!hero) return;

    const page = window.location.pathname.split("/").pop() || "index.html";
    const images = {
        "menu.html":
            "https://images.unsplash.com/photo-1565299624946-b28f40a0ae38?w=900",
        "plans.html":
            "https://images.unsplash.com/photo-1547592180-85f173990554?w=900",
        "my-meal-plan.html":
            "https://images.unsplash.com/photo-1498837167922-ddd27525d352?w=900",
        "cart.html":
            "https://images.unsplash.com/photo-1542838132-92c53300491e?w=900",
        "orders.html":
            "https://images.unsplash.com/photo-1504674900247-0877df9cc836?w=900",
        "profile.html":
            "https://images.unsplash.com/photo-1556742049-0cfed4f6a45d?w=900",
        "about.html":
            "https://images.unsplash.com/photo-1556911220-bff31c812dba?w=900",
        "contact.html":
            "https://images.unsplash.com/photo-1528747045269-390fe33c19f2?w=900"
    };

    const copy = document.createElement("div");
    copy.className = "page-hero-copy";
    while (hero.firstChild) {
        copy.appendChild(hero.firstChild);
    }

    const imageWrap = document.createElement("div");
    imageWrap.className = "page-hero-image";
    const image = document.createElement("img");
    image.src = images[page];
    image.alt = "CLOUD BITE experience";
    imageWrap.appendChild(image);

    hero.classList.add("page-hero-with-image");
    hero.append(copy, imageWrap);
}

document.addEventListener("DOMContentLoaded", function () {
    const page = window.location.pathname.split("/").pop() || "index.html";
    const pageName = page === "index.html" ? "home" : page.replace(".html", "");

    document.querySelectorAll("[data-site-nav] a[data-page]").forEach(link => {
        link.classList.toggle("active", link.dataset.page === pageName);
    });

    refreshCartCount();
    createProfileMenu();
    addPageHeroImage();
});
