#include "httplib.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

const char* const CUSTOMER_FILE = "customers.txt";
const char* const ORDER_FILE = "orders.txt";

struct Customer {
    std::string name;
    std::string phone;
    std::string address;
    std::string password;
};

std::string json_escape(const std::string& value) {
    std::ostringstream escaped;
    for (unsigned char character : value) {
        switch (character) {
            case '"': escaped << "\\\""; break;
            case '\\': escaped << "\\\\"; break;
            case '\b': escaped << "\\b"; break;
            case '\f': escaped << "\\f"; break;
            case '\n': escaped << "\\n"; break;
            case '\r': escaped << "\\r"; break;
            case '\t': escaped << "\\t"; break;
            default:
                if (character < 0x20) {
                    const char hex[] = "0123456789abcdef";
                    escaped << "\\u00"
                            << hex[character >> 4]
                            << hex[character & 0x0f];
                } else {
                    escaped << character;
                }
        }
    }
    return escaped.str();
}

bool extract_json_string(const std::string& json,
                         const std::string& key,
                         std::string& value) {
    const std::string search = "\"" + key + "\"";
    std::size_t key_position = json.find(search);
    if (key_position == std::string::npos) return false;

    std::size_t colon = json.find(':', key_position + search.length());
    if (colon == std::string::npos) return false;

    std::size_t opening_quote = json.find('"', colon + 1);
    if (opening_quote == std::string::npos) return false;

    value.clear();
    bool escaped = false;
    for (std::size_t i = opening_quote + 1; i < json.length(); ++i) {
        char character = json[i];
        if (escaped) {
            switch (character) {
                case '"': value += '"'; break;
                case '\\': value += '\\'; break;
                case 'n': value += '\n'; break;
                case 'r': value += '\r'; break;
                case 't': value += '\t'; break;
                default: value += character;
            }
            escaped = false;
        } else if (character == '\\') {
            escaped = true;
        } else if (character == '"') {
            return true;
        } else {
            value += character;
        }
    }

    return false;
}

std::string customer_json(const Customer& customer) {
    std::ostringstream json;
    json << "{\"name\":\"" << json_escape(customer.name)
         << "\",\"phone\":\"" << json_escape(customer.phone)
         << "\",\"address\":\"" << json_escape(customer.address)
         << "\",\"password\":\"" << json_escape(customer.password)
         << "\"}";
    return json.str();
}

bool parse_customer(const std::string& json, Customer& customer) {
    return extract_json_string(json, "name", customer.name)
        && extract_json_string(json, "phone", customer.phone)
        && extract_json_string(json, "address", customer.address)
        && extract_json_string(json, "password", customer.password);
}

std::vector<Customer> read_customers() {
    std::vector<Customer> customers;
    std::ifstream input(CUSTOMER_FILE);
    std::string line;

    while (std::getline(input, line)) {
        Customer customer;
        if (parse_customer(line, customer)) {
            customers.push_back(customer);
        }
    }

    return customers;
}

void set_cors(httplib::Response& response) {
    response.set_header("Access-Control-Allow-Origin", "*");
    response.set_header("Access-Control-Allow-Headers", "Content-Type");
    response.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
}

void send_json(httplib::Response& response,
               int status,
               const std::string& json) {
    set_cors(response);
    response.status = status;
    response.set_content(json, "application/json");
}

std::string customer_response(const Customer& customer) {
    std::ostringstream json;
    json << "{\"status\":\"success\",\"customer\":{"
         << "\"name\":\"" << json_escape(customer.name)
         << "\",\"phone\":\"" << json_escape(customer.phone)
         << "\",\"address\":\"" << json_escape(customer.address)
         << "\"}}";
    return json.str();
}

} // namespace

int main() {
    httplib::Server server;

    server.Options(R"(/api/.*)", [](const httplib::Request&,
                                     httplib::Response& response) {
        set_cors(response);
        response.status = 204;
    });

    server.Get("/api/health", [](const httplib::Request&,
                                 httplib::Response& response) {
        send_json(response, 200,
                  R"({"status":"success","message":"CLOUD BITE Backend Connected!"})");
    });

    // Get all food items from Admin food.txt
    server.Get("/api/foods", [](const httplib::Request&,
                                httplib::Response& response) {
        std::ifstream input("..\\..\\Backend\\food.txt");

        if (!input.is_open()) {
            send_json(response, 500,
                      R"({"status":"error","message":"Unable to read food data."})");
            return;
        }

        std::ostringstream json;
        json << "{\"status\":\"success\",\"foods\":[";

        std::string line;
        bool first = true;

        while (std::getline(input, line)) {
            std::istringstream row(line);
            std::string name;
            std::string priceText;

            if (std::getline(row, name, '|') &&
                std::getline(row, priceText) && !name.empty()) {
                try {
                    double price = std::stod(priceText);

                    if (!first) json << ",";

                    json << "{\"name\":\"" << json_escape(name)
                         << "\",\"price\":" << price << "}";

                    first = false;
                }
                catch (...) {
                    continue;
                }
            }
        }

        json << "]}";
        send_json(response, 200, json.str());
    });
    server.Post("/api/register", [](const httplib::Request& request,
                                    httplib::Response& response) {
        Customer customer;
        if (!parse_customer(request.body, customer)
            || customer.name.empty()
            || customer.phone.empty()
            || customer.address.empty()
            || customer.password.empty()) {
            send_json(response, 400,
                      R"({"status":"error","message":"All registration fields are required."})");
            return;
        }

        for (const Customer& saved : read_customers()) {
            if (saved.phone == customer.phone) {
                send_json(response, 409,
                          R"({"status":"error","message":"This phone number is already registered."})");
                return;
            }
        }

        std::ofstream output(CUSTOMER_FILE, std::ios::app);
        if (!output.is_open()) {
            send_json(response, 500,
                      R"({"status":"error","message":"Unable to save customer."})");
            return;
        }

        output << customer_json(customer) << '\n';
        send_json(response, 201, customer_response(customer));
    });

    server.Post("/api/login", [](const httplib::Request& request,
                                 httplib::Response& response) {
        std::string phone;
        std::string password;
        if (!extract_json_string(request.body, "phone", phone)
            || !extract_json_string(request.body, "password", password)
            || phone.empty()
            || password.empty()) {
            send_json(response, 400,
                      R"({"status":"error","message":"Phone and password are required."})");
            return;
        }

        for (const Customer& customer : read_customers()) {
            if (customer.phone == phone && customer.password == password) {
                send_json(response, 200, customer_response(customer));
                return;
            }
        }

        send_json(response, 401,
                  R"({"status":"error","message":"Invalid phone number or password."})");
    });

    server.Post("/api/profile", [](const httplib::Request& request,
                                   httplib::Response& response) {
        std::string current_phone;
        std::string phone;
        std::string name;
        std::string address;
        if (!extract_json_string(request.body, "currentPhone", current_phone)
            || !extract_json_string(request.body, "phone", phone)
            || !extract_json_string(request.body, "name", name)
            || !extract_json_string(request.body, "address", address)
            || current_phone.empty()
            || phone.empty()
            || name.empty()
            || address.empty()) {
            send_json(response, 400,
                      R"({"status":"error","message":"Profile fields are required."})");
            return;
        }

        std::vector<Customer> customers = read_customers();
        bool found = false;
        for (Customer& customer : customers) {
            if (customer.phone == current_phone) {
                for (const Customer& other_customer : customers) {
                    if (&other_customer != &customer
                        && other_customer.phone == phone) {
                        send_json(response, 409,
                                  R"({"status":"error","message":"This phone number is already registered."})");
                        return;
                    }
                }

                customer.name = name;
                customer.phone = phone;
                customer.address = address;
                found = true;
                break;
            }
        }

        if (!found) {
            send_json(response, 404,
                      R"({"status":"error","message":"Customer not found."})");
            return;
        }

        std::ofstream output(CUSTOMER_FILE, std::ios::trunc);
        if (!output.is_open()) {
            send_json(response, 500,
                      R"({"status":"error","message":"Unable to update profile."})");
            return;
        }

        for (const Customer& customer : customers) {
            output << customer_json(customer) << '\n';
        }

        send_json(response, 200,
                  "{\"status\":\"success\",\"message\":\"Profile updated.\"}");
    });

    server.Post("/api/orders", [](const httplib::Request& request,
                                  httplib::Response& response) {
        if (request.body.empty()) {
            send_json(response, 400,
                      R"({"status":"error","message":"Order data is required."})");
            return;
        }

        std::ofstream output(ORDER_FILE, std::ios::app);
        if (!output.is_open()) {
            send_json(response, 500,
                      R"({"status":"error","message":"Unable to save order."})");
            return;
        }

        output << request.body << '\n';
        const auto now = std::chrono::system_clock::now().time_since_epoch();
        const long long order_id =
            std::chrono::duration_cast<std::chrono::milliseconds>(now).count();

        send_json(response, 201,
                  "{\"status\":\"success\",\"orderID\":\""
                      + std::to_string(order_id) + "\"}");
    });

    std::cout << "CLOUD BITE Server Started!" << std::endl;
    std::cout << "API: http://127.0.0.1:8080/api/health" << std::endl;
    server.listen("127.0.0.1", 8080);

    return 0;
}
