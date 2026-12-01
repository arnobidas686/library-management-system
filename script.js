// Library Management System

let books = JSON.parse(localStorage.getItem("books")) || [];
let members = JSON.parse(localStorage.getItem("members")) || [];
let transactions = JSON.parse(localStorage.getItem("transactions")) || [];

// Save all records
function saveData() {
    localStorage.setItem("books", JSON.stringify(books));
    localStorage.setItem("members", JSON.stringify(members));
    localStorage.setItem("transactions", JSON.stringify(transactions));
}

// Show selected section
function showSection(id) {
    document.querySelectorAll("main section").forEach(section => {
        section.hidden = true;
    });

    document.getElementById(id).hidden = false;

    if (id === "books") displayBooks();
    if (id === "dashboard") updateDashboard();
    if (id === "members") displayMembers();
    if (id === "transactions") displayTransactions();
}

// Update dashboard
function updateDashboard() {
    document.getElementById("totalBooks").textContent = books.length;

    document.getElementById("availableBooks").textContent =
        books.filter(book => !book.issued).length;

    document.getElementById("issuedBooks").textContent =
        books.filter(book => book.issued).length;

    document.getElementById("totalMembers").textContent = members.length;
}

// Add new book
function addBook() {
    let id = document.getElementById("bookID").value.trim();
    let title = document.getElementById("bookTitle").value.trim();
    let author = document.getElementById("bookAuthor").value.trim();

    if (!id || !title || !author) {
        alert("Please fill all book details.");
        return;
    }

    if (books.some(book => book.id === id)) {
        alert("Book ID already exists!");
        return;
    }

    books.push({
        id,
        title,
        author,
        issued: false,
        issuedTo: "None"
    });

    saveData();

    transactions.unshift("Added book: " + title);

    saveData();

    alert("Book added successfully!");

    document.getElementById("bookID").value = "";
    document.getElementById("bookTitle").value = "";
    document.getElementById("bookAuthor").value = "";

    updateDashboard();
}

// Display books
function displayBooks(list = books) {
    let output = `
    <table>
        <tr>
            <th>ID</th>
            <th>Title</th>
            <th>Author</th>
            <th>Status</th>
            <th>Issued To</th>
            <th>Action</th>
        </tr>`;

    list.forEach(book => {
        output += `
        <tr>
            <td>${book.id}</td>
            <td>${escapeHTML(book.title)}</td>
            <td>${escapeHTML(book.author)}</td>
            <td>${book.issued ? "Issued" : "Available"}</td>
            <td>${escapeHTML(book.issuedTo)}</td>
            <td>
                ${!book.issued
                    ? `<button onclick="removeBook('${book.id}')">Remove</button>`
                    : "Cannot remove"}
            </td>
        </tr>`;
    });

    output += "</table>";

    document.getElementById("bookList").innerHTML =
        list.length ? output : "<p>No books found.</p>";
}

// Search books
function searchBooks() {
    let query = document.getElementById("searchBook")
        .value.trim().toLowerCase();

    let result = books.filter(book =>
        book.id.toLowerCase().includes(query) ||
        book.title.toLowerCase().includes(query)
    );

    displayBooks(result);
}

// Issue book
function issueBook() {
    let id = document.getElementById("issueID").value.trim();
    let student = document.getElementById("studentName").value.trim();
    let date = document.getElementById("issueDate").value;

    if (!id || !student || !date) {
        alert("Please enter all details.");
        return;
    }

    let book = books.find(book => book.id === id);

    if (!book) {
        alert("Book ID not found!");
        return;
    }

    if (book.issued) {
        alert("This book is already issued!");
        return;
    }

    book.issued = true;
    book.issuedTo = student;
    book.issueDate = date;

    transactions.unshift(
        `Issued "${book.title}" to ${student} on ${date}`
    );

    saveData();

    alert("Book issued successfully!");

    document.getElementById("issueID").value = "";
    document.getElementById("studentName").value = "";
    document.getElementById("issueDate").value = "";

    updateDashboard();
}

// Return book
function returnBook() {
    let id = document.getElementById("returnID").value.trim();
    let days = Number(document.getElementById("daysKept").value);

    if (!id || !document.getElementById("daysKept").value ||
        !Number.isInteger(days) || days < 0) {
        alert("Enter a valid Book ID and number of days.");
        return;
    }

    let book = books.find(book => book.id === id);

    if (!book) {
        alert("Book ID not found!");
        return;
    }

    if (!book.issued) {
        alert("This book is not currently issued!");
        return;
    }

    let fine = days > 14 ? (days - 14) * 5 : 0;

    book.issued = false;
    book.issuedTo = "None";
    delete book.issueDate;

    transactions.unshift(
        `Returned "${book.title}". Fine: Rs. ${fine}`
    );

    saveData();

    document.getElementById("fineResult").innerHTML =
        `<h3>Return Successful</h3>
         <p>Days kept: ${days}</p>
         <p>Late fine: ₹${fine}</p>`;

    document.getElementById("returnID").value = "";
    document.getElementById("daysKept").value = "";

    updateDashboard();
}

// Remove book
function removeBook(id) {
    let book = books.find(book => book.id === id);

    if (!book || book.issued) {
        alert("Issued books cannot be removed.");
        return;
    }

    if (confirm("Are you sure you want to remove this book?")) {
        books = books.filter(book => book.id !== id);

        transactions.unshift("Removed book: " + book.title);

        saveData();

        displayBooks();
        updateDashboard();

        alert("Book removed successfully!");
    }
}

// Add member
function addMember() {
    let name = document.getElementById("memberName").value.trim();
    let id = document.getElementById("memberID").value.trim();

    if (!name || !id) {
        alert("Please enter member details.");
        return;
    }

    if (members.some(member => member.id === id)) {
        alert("Member ID already exists!");
        return;
    }

    members.push({ name, id });

    transactions.unshift("New member registered: " + name);

    saveData();

    alert("Member added successfully!");

    document.getElementById("memberName").value = "";
    document.getElementById("memberID").value = "";

    displayMembers();
    updateDashboard();
}

// Display members
function displayMembers() {
    let output = `
    <table>
        <tr>
            <th>Student ID</th>
            <th>Name</th>
        </tr>`;

    members.forEach(member => {
        output += `
        <tr>
            <td>${escapeHTML(member.id)}</td>
            <td>${escapeHTML(member.name)}</td>
        </tr>`;
    });

    output += "</table>";

    document.getElementById("memberList").innerHTML =
        members.length ? output : "<p>No members registered.</p>";
}

// Display transactions
function displayTransactions() {
    let output = transactions.length
        ? transactions.map(item => `<p>• ${escapeHTML(item)}</p>`).join("")
        : "<p>No transactions yet.</p>";

    document.getElementById("transactionList").innerHTML = output;
}

// Safely display user-entered text
function escapeHTML(value) {
    return String(value).replace(/[&<>"']/g, char => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[char]);
}

// Initial setup
updateDashboard();
showSection("dashboard");
