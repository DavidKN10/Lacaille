const serverIp = window.location.hostname;

function fetchAndDisplayFiles() {
  fetch(`http://${serverIp}:3000/files`)
    .then((response) => response.json())
    .then((files) => {
      const fileList = document.getElementById("file-list");
      fileList.innerHTML = "";

      files.forEach((file) => {
        const row = document.createElement("tr");

        row.innerHTML = `
          <td>${file.name}</td> 
          <td>${file.date}</td> 
          <td>${file.type}</td> 
          <td>${file.size}</td> `;

        fileList.appendChild(row);
      });
    })
    .catch((error) => {
      console.error("Error fetching file list.", error);
    });
}

document.addEventListener("DOMContentLoaded", fetchAndDisplayFiles);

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

  fetchAndDisplayFiles();
});