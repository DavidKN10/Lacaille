const serverIp = window.location.hostname;
console.log(serverIp);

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
});