const roomsGrid = document.getElementById('room-grid');
const refreshButton = document.getElementById('refreshButton');

function buildRoomCard(room) {
    const card = document.createElement('article');
    card.className = 'room-card';

    card.innerHTML = `
        <div class="room-header">
            <span class="status-dot ${room.status}"></span>
            <span class="room-number">${room.room_number}</span>
        </div>
        <p class="status-pill ${room.status}">
	${room.status === "available" ? "😊 Available" : "☹ Occupied"}</p>
        <p class="timestamp-label">Last updated</p>
        <p class="room-timestamp">${room.timestamp}</p>
	<p class="timestamp-label">Last occupied</p>
	<p class="room-timestamp">${room.last_occupied || "Not recently occupied"}</p>
    `;
    return card;
}

async function loadRooms() {
    roomsGrid.innerHTML = '<p>Loading rooms...</p>';

    try {
        const response = await fetch('/api/rooms');
        const rooms = await response.json();

        roomsGrid.innerHTML = '';
        rooms.forEach((room) => {
            roomsGrid.appendChild(buildRoomCard(room));
        });
    } catch (error) {
        roomsGrid.innerHTML = '<p>Could not load room data.</p>';
        console.error(error);
    }
}

refreshButton.addEventListener('click', loadRooms);
window.addEventListener('DOMContentLoaded', loadRooms);
