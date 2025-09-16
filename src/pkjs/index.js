var Mealie = require('./mealie');
var Secrets = require('./secrets');

Mealie.setBase(Secrets.base);
Mealie.setToken(Secrets.apiKey);

Pebble.addEventListener('ready', 
  function(e) {
    console.log('PebbleKit JS ready!');
  }
);

function sendData(dictionary) {
    Pebble.sendAppMessage(dictionary,
      function(e) {
        console.log('Message sent to Pebble successfully!');
      },
      function(e) {
        console.log('Error sending message to Pebble!');
      }
    );
}

function handleRequest(payload) {
	switch(payload.REQUEST) {
		
		case "RECIPE_ID":
			console.log(`RECIPE_ID request received: id=${payload.RECIPE_ID}`);
			sendData({
				RESPONSE: 100	
			});
			break;
			
		default:
			console.log('Unable to handle request type ' + payload.REQUEST);
	}
}


Pebble.addEventListener('appmessage',
  function(e) {
	  var payload = e.payload;
	  
	  handleRequest(payload);
	  
      console.log('AppMessage received!' + JSON.stringify(payload));
      sendData();
  }                     
);
