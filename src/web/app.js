const serverIp = window.location.hostname;
let files = [];
let sortOrder = {
  name: "desc",
  date: "desc",
  size: "desc",
}

function getFileIcon(type) {
  switch(type) {
    case "pdf" : return `<i class="fa-regular fa-file-pdf" style="color: rgb(255, 255, 255);"></i>`;
    case "jpg" : return `<i class="fa-regular fa-file-image" style="color: rgb(255, 255, 255);"></i>`;
    case "png" : return `<i class="fa-regular fa-file-image" style="color: rgb(255, 255, 255);"></i>`;
    case "jpeg" : return `<i class="fa-regular fa-file-image" style="color: rgb(255, 255, 255);"></i>`;
    case "gif": return `<i class="fa-regular fa-file-image" style="color: rgb(255, 255, 255);"></i>`;
    case "zip" : return `<i class="fa-regular fa-file-zipper" style="color: rgb(255, 255, 255);"></i>`;
    case "folder" : return `<i class="fa-solid fa-folder" style="color: rgb(255, 255, 255);"></i>`;
    case "txt" : return `<i class="fa-regular fa-file-lines" style="color: rgb(255, 255, 255);"></i>`;
    case "mp4" : return `<i class="fa-regular fa-file-video" style="color: rgb(255, 255, 255);"></i>`;
    case "mp3" : return `<i class="fa-solid fa-music" style="color: rgb(255, 255, 255);"></i>`;
    default: return `<i class="fa-regular fa-file" style="color: rgb(255, 255, 255);"></i>`;
  }
}

function renderFileList(files) {
  const fileList = document.getElementById("file-list");
  fileList.innerHTML = "";
  files.forEach((file, index) => {
    const row = document.createElement("tr");

    row.innerHTML = `
      <td><input type="checkbox" class="file-checkbox" data-index="${index}"/></td>
      <td>${getFileIcon(file.type)} ${file.name}</td>
      <td>${file.date}</td>
      <td>${file.type}</td>
      <td>${file.size}</td>
    `;
    fileList.appendChild(row);
  });

  // event listener for "Select All"
  document.getElementById("select-all").addEventListener("change", (event) => {
    const isChecked = event.target.checked;
    document.querySelectorAll(".file-checkbox").forEach((checkbox) => {
      checkbox.checked = isChecked;
    });
  });
}

function sortFiles(criteria) {
  sortOrder[criteria] = sortOrder[criteria] === "asc" ? "desc": "asc";

  files.sort((a, b) => {
    let comparison = 0;

    if (criteria === "name") {
      comparison = a.name.localeCompare(b.name);
    } else if (criteria === "date") {
      comparison = new Date(a.date) - new Date(b.date);
    } else if (criteria === "size") {
      comparison = a.size - b.size;
    }

    // reverse comparison if descending
    return sortOrder[criteria] === "desc" ? -comparison : comparison;
  });
  renderFileList(files);
}

function fetchAndDisplayFiles() {
  fetch(`http://${serverIp}:3000/files`)
    .then((response) => response.json())
    .then((fetchedFiles) => {
      files = fetchedFiles;
      renderFileList(files);
    })
    .catch((error) => {
      console.error("Error fetching file list.", error);
    });
}

function deleteSelectedFiles() {
  const selectedIndexes = Array.from(
    document.querySelectorAll(".file-checkbox:checked")
  ).map((checkbox) => parseInt(checkbox.getAttribute("data-index")));

  const selectedFiles = selectedIndexes.map((index) => files[index]);

  if (selectedFiles.length === 0) {
    alert("No files selected for deletion.");
    return;
  }

  const confirmation = confirm(
    `Are you sure you want to delete ${selectedFiles.length} file(s)?`
  );
  if (!confirmation) {
    return;
  }

  selectedFiles.forEach((file) => {
  fetch(`http://${serverIp}:3000/delete?filename=${encodeURIComponent(file.name)}&type=${encodeURIComponent(file.type)}`, {
      method: "DELETE",
    })
      .then((response) => {
        if (response.ok) {
          console.log(`File ${file.name} delete successfully.`);
        } else {
          console.error(`Failed to delete file ${file.name}`);
        }
      })
      .catch((error) => {
        console.error(`Error deleting file ${file.name}: `, error);
      });
  });

  fetchAndDisplayFiles();
}

document.addEventListener("DOMContentLoaded", () => {
  fetchAndDisplayFiles();

  document.querySelectorAll(".sort-button").forEach((button) => {
    button.addEventListener("click", () => {
      const sortCriteria = button.getAttribute("data-sort");
      sortFiles(sortCriteria);
    });
  });
});

document.getElementById("delete-selected-button").addEventListener("click", deleteSelectedFiles);

document.getElementById("upload-button").addEventListener("click", () => {
  const input = document.createElement("input");
  input.type = "file";
  input.style.display = "none";
  document.body.appendChild(input);
  input.click();
  
  input.addEventListener("change", (event) => {
    const file = event.target.files[0];
    if (file) {
      const formData = new FormData();
      formData.append("file", file);

      // Send the file to the server
      fetch(`http://${serverIp}:3000/upload?filename=` + encodeURIComponent(file.name), {
        method: "POST",
        body: file,
      })
        .then((response) => {
          if (response.ok) {
            console.log("File uploaded successfully");
            fetchAndDisplayFiles();
          } else {
            console.error("Failed to upload file");
          }
        })
        .catch((error) => {
          console.error("Error uploading file:", error);
        });
    }
    document.body.removeChild(input);
  });
});