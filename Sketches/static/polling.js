let table = document.getElementById("full_table");
let body = document.getElementById("table_body");
let json_response = [];

const fetch_data = async () => {
    const response = await fetch("http://10.30.1.1:3000/poll");
    const data = await response.json();
    json_response = data;
    add_row();
    return data;
}

function add_row() {
    if(body.rows.length < json_response.length) {
        for(let i = body.rows.length; i < json_response.length; i++) {
            let row = table.insertRow(-1);

            let c1 = row.insertCell(0);
            let c2 = row.insertCell(1);
            let c3 = row.insertCell(2);
            let c4 = row.insertCell(3);
    
            c1.innerText = json_response[i][0];
            if(json_response[i][1]) {
                c2.innerText = "True";
            } else {
                c2.innerText = "False";
            }

            if(json_response[i][2]) {
                c3.innerText = "True";
            } else {
                c3.innerText = "False";
            }
            c4.innerText = json_response[i][3];
        }
    }
}

setInterval(fetch_data, 1000);