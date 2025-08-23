var Mealie = require('./mealie');
var Secrets = require('./secrets');

Mealie.setBase(Secrets.base);
Mealie.setToken(Secrets.apiKey);

Pebble.addEventListener('ready', 
  function(e) {
    console.log('PebbleKit JS ready!');
    Mealie.getShoppingLists(function (data) {
        console.log(data);
    });

    setInterval(myTimer, 1000);
  }
);

function sendData() {
    var dictionary = {
      'temp': Math.random() * 10,
      'hello': 'hello world!'
    };

    Pebble.sendAppMessage(dictionary,
      function(e) {
        console.log('Message sent to Pebble successfully!');
      },
      function(e) {
        console.log('Error sending message to Pebble!');
      }
    );
}



function myTimer() {
    sendData();
}

Pebble.addEventListener('appmessage',
  function(e) {
      console.log('AppMessage received!');
      sendData();
  }                     
);
