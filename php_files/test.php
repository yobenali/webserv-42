<?php
// URL of the webpage you want to retrieve
$url = "https://samplefocus.com/";

// Fetch the content of the webpage
$content = file_get_contents($url);

// Output the retrieved content
echo $content;
?>
