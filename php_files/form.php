

<?php
    if(isset($_POST['d'])){
        $name = $_POST['name'];
        echo $name;
    }
    else{
        echo "no";
    }

?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
<form method="POST" action="form.php">
    <input name="name" />
    <button type="submit" name="d">send</button> 
</form>
</body>
</html>
