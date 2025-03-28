var UI = require('ui');
var Vector2 = require('vector2');

var Mealie = require('mealie');

const token = '***REMOVED***';

Mealie.setToken(token);
Mealie.setBase('***REMOVED***');

function showTextBox(title, body) {
    var card = new UI.Card({
      title: title
    });
    card.body(body);
    card.show();
}

function showShoppingLists() {
    Mealie.getShoppingListItems(function (items) {
        var menu = new UI.Menu({
            sections: [{
                items: items.map( (i) => ({ title: i[0], id: i[1]}))
            }]
        });

        menu.on('select', function(e) {
            console.log('List item: ' + e.item.title);
            showTextBox('List Item', e.item.title);
        });

        menu.show();
    });
}

function showMainMenu() {
    var mainMenu = new UI.Menu({
        sections: [{
          items: [
              {
                title: 'Shopping Lists',
                onPress: function(e) {
                    showShoppingLists();
                }
              }
          ]
        }]
    });

    mainMenu.on('select', function(e) {
        e.item.onPress(e);
    });

    mainMenu.show();
}

// showMainMenu();
showShoppingLists();
