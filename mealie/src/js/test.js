
var Mealie = require('./mealie');

const token = '***REMOVED***';

Mealie.setToken(token);
Mealie.setBase('***REMOVED***');

Mealie.getShoppingListItems(function(items) {
    console.log(items.map((x) => ({
            title: 'hello'
    })))
});
