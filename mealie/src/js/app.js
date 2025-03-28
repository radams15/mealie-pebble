var UI = require('ui');
var Feature = require('platform/feature');
var Settings = require('settings');

var Clay = require('clay');
var clayConfig = require('config');

var Mealie = require('mealie');

var clay = new Clay(clayConfig);

Pebble.addEventListener('showConfiguration', function(e) {
  Pebble.openURL(clay.generateUrl());
});

Pebble.addEventListener('webviewclosed', function(e) {
    console.log('Event!');
  if (e && !e.response) {
    return;
  }
  var dict = clay.getSettings(e.response);

  Settings.option(dict);
});


var baseUrl = Settings.option('baseUrl');
var apiKey = Settings.option('apiKey');

Mealie.setToken(apiKey);
Mealie.setBase(baseUrl);

var titleColor = Feature.color('black', 'black');
var subtitleColor = Feature.color('#AAAAAA', 'black');
var bodyColor = Feature.color('black', 'black');
var backgroundColor = Feature.color('#FFAA00', 'white');


function showTextBox(title, body) {
    var card = new UI.Card({
        title: title,
        scrollable: true,

        titleColor: titleColor,
        subtitleColor: subtitleColor,
        bodyColor: bodyColor,
        backgroundColor: backgroundColor
    });
    card.body(body);
    card.show();
}

function showList(items) {
    var menu = new UI.Menu({
        sections: [{
            items: items
        }],

        titleColor: titleColor,
        subtitleColor: subtitleColor,
        bodyColor: bodyColor,
        backgroundColor: backgroundColor
    });

    menu.on('select', function(e) {
        showTextBox('List Item', e.item.title);
    });

    menu.show();
}


function showShoppingLists() {
    Mealie.getShoppingListItems(function (items) {
        showList(items.map( (i) => ({ title: i[0], id: i[1]})));
    });
}

function showRecipe(id) {
    Mealie.getRecipe(id, function (name, ingredients, instructions, id) {
        var menu = new UI.Menu({
            sections: [{
              items: [
                  {
                    title: 'Ingredients',
                    onPress: function(e) {
                        showList(ingredients.map((x) => ({title: x[0]})));
                    }
                  },
                  {
                    title: 'Steps',
                    onPress: function(e) {
                        showList(instructions.map((x) => ({title: x[0]})));
                    }
                  }
              ]
            }],

            titleColor: titleColor,
            subtitleColor: subtitleColor,
            bodyColor: bodyColor,
            backgroundColor: backgroundColor
        });

        menu.on('select', function(e) {
            e.item.onPress(e);
        });

        menu.show();
    });
}

function showMealplans() {
    Mealie.getMealplans(function (items) {
        var menu = new UI.Menu({
            sections: [{
                items: items.map( (i) => ({
                    title: i[0],
                    subtitle: i[1],
                    id: i[2],
                    onClick: function(e) {
                        showRecipe(i[2]);
                    }
                }))
            }],

            titleColor: titleColor,
            subtitleColor: subtitleColor,
            bodyColor: bodyColor,
            backgroundColor: backgroundColor
        });

        menu.on('select', function(e) {
            e.item.onClick(e);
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
                onClick: function(e) {
                    showShoppingLists();
                }
              },
              {
                title: 'Meal Plans',
                onClick: function(e) {
                    showMealplans();
                }
              }
          ]
        }],

        titleColor: titleColor,
        subtitleColor: subtitleColor,
        bodyColor: bodyColor,
        backgroundColor: backgroundColor
    });

    mainMenu.on('select', function(e) {
        e.item.onClick(e);
    });

    mainMenu.show();
}

if(baseUrl != '' && apiKey != '') {
    showMainMenu();
} else {
    showTextBox('Update Settings', 'Please set the base URL and API key in the settings, then re-open the app');
}
