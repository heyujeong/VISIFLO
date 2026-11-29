<%@page import="visiflo.visifloDo"%>
<%@page import="java.util.ArrayList"%>
<%@ page language="java" contentType="text/html; charset=UTF-8"
    pageEncoding="UTF-8"%>
<!DOCTYPE html>
<html>
<jsp:useBean id="vdao" class="visiflo.visifloDao" />
<%
	ArrayList<visifloDo> vList = vdao.getAllWifi(); //전체 주소록 가져옴
%>
<head>
    <meta charset="UTF-8">
    <title>VISIFLO</title>
</head>

<style>
html, body { margin: 0; padding: 0; height: 100%; }
.header { width: 85%; height: 15%;float: right ; 
background: rgb(118, 193, 237); }
.nav { width: 15%; height: 100%; float: left; 
background: white; }
.section { width: 15%; height: 70%; float: left; 
background: white; }
h3 {
font : italic bold 25px consolas, sans-serif; }
p { 
background : rgb(118, 193, 237);
width : 80%;
padding : 10%; }

#round4 { border-radius : 5px 5px; } 

       /* UI Object 가로 */
       .h_graph ul{margin:0 50px 0 50px;padding:1px 0 0 0;border:1px solid #ddd;border-top:0;border-right:0;font-size:11px;font-family:Tahoma, Geneva, sans-serif;list-style:none}
        .h_graph li{position:relative;margin:10px 0;vertical-align:top;white-space:nowrap}
        .h_graph .g_term{position:absolute;top:0;left:-50px;width:40px;font-weight:bold;color:#767676;line-height:20px;text-align:right}
        .h_graph .g_bar{display:inline-block;position:relative;height:20px;border:1px solid rgb(118, 193, 237);border-left:0;background:rgb(118, 193, 237)}
        .h_graph .g_bar span{position:absolute;top:0;right:-50px;width:40px;color:#767676;line-height:20px}
        
        

canvas { border: 1px solid black; }

</style>
<body>
    <header class="header"><h3>VISIFLO > 실시간 학생 분포도</h3></header> 
<nav class="nav">
    <p id="round4">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; VISIFLO</p><hr>


    <button onclick="location.href='list.jsp'">실시간 데이터</button><br>
    <button> 냉난방 조절</button><br>
</nav> 
<section class="section">
<h4> 분석영역</h4>
<form>
<select name="place"> 
<option value="1" selected>정보문화관1층</option> 
<option value="2" >정보문화관2층</option>
<option value="3">정보문화관3층</option>
<option value="4">정보문화관4층</option>
<option value="5">정보문화관5층</option>
<option value="6">정보문화관6층</option>
<option value="7">정보문화관7층</option>
</select> 
</form>
<h4>학생 수 현황</h4>
<ul> 
    <li> 전체: 300
    <li> 정보문화관 1층: 50
</ul>
<h4>시간별 지표</h4>
 <!-- UI Object 가로 -->
 <div class="h_graph">
    <ul>
        <li><span class="g_term">10</span><span class="g_bar" style="width:50%"><span></span></span></li>
        <li><span class="g_term">11</span><span class="g_bar" style="width:50%"><span></span></span></li>
        <li><span class="g_term">12</span><span class="g_bar" style="width:50%"><span></span></span></li>
        <li><span class="g_term">1</span><span class="g_bar" style="width:30%"><span></span></span></li>
        <li><span class="g_term">2</span><span class="g_bar" style="width:40%"><span></span></span></li>
        <li><span class="g_term">3</span><span class="g_bar" style="width:40%"><span></span></span></li>
        <li><span class="g_term">4</span><span class="g_bar" style="width:40%"><span></span></span></li>
    </ul>
</div>


</section>

<h3>1F</h3>
<canvas id="mycanvas"/>

<script type="text/javascript">
var canvas = document.getElementById('mycanvas');
canvas.width = 1000;
canvas.height = 700;
var context = canvas.getContext('2d');

context.fillStyle = "rgb(118, 193, 237)";
context.fillRect(70,60,900,600);



/* // 도형 부분 삭제
context.clearRect(50,50,500,450);

context.beginPath();
context.moveTo(750,60);
context.lineTo(750,660);
context.moveTo(550,170);
context.lineTo(970,170);
context.moveTo(550,270);
context.lineTo(970,270);
context.moveTo(550,370);
context.lineTo(970,370);
context.moveTo(550,470);
context.lineTo(970,470);
context.stroke(); */


</script>

</body>
</html>